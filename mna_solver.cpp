#include "mna_solver.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace breadboard {

namespace {
constexpr double kPi = 3.14159265358979323846;
}

void BiquadLPF::configure(double fc_norm) {
    if (fc_norm >= 0.49) {
        b0 = 1.0; b1 = 0.0; b2 = 0.0; a1 = 0.0; a2 = 0.0;
        reset();
        return;
    }
    const double k = std::tan(kPi * fc_norm);
    const double k2 = k * k;
    const double sqrt2 = 1.4142135623730951;
    const double norm = 1.0 / (1.0 + sqrt2 * k + k2);
    b0 = k2 * norm;
    b1 = 2.0 * b0;
    b2 = b0;
    a1 = 2.0 * (k2 - 1.0) * norm;
    a2 = (1.0 - sqrt2 * k + k2) * norm;
    reset();
}

MNASolver::MNASolver() = default;

bool MNASolver::compile(const CompiledNetlist& net,
                        double sample_rate,
                        int oversample_factor,
                        double initial_vcc,
                        const std::array<double, 4>& initial_pots) {
    status_ = net.status;
    num_nodes_ = net.num_nodes;
    vcc_node_ = net.vcc_node;
    in_node_ = net.in_node;
    out_node_ = net.out_node;

    resistors_.clear();
    pots_.clear();
    caps_.clear();
    inds_.clear();
    diodes_.clear();
    bjts_.clear();
    opamps_.clear();

    v_sol_.fill(0.0);
    v_next_.fill(0.0);
    G_static_.fill(0.0);

    vcc_smooth_ = initial_vcc;
    pots_smooth_ = initial_pots;
    dc_x1_ = 0.0;
    dc_y1_ = 0.0;

    if (oversample_factor != 1 && oversample_factor != 2 && oversample_factor != 4) {
        oversample_factor = 2;
    }
    sample_rate_ = (sample_rate > 1000.0) ? sample_rate : 48000.0;
    oversample_ = oversample_factor;
    dt_ = 1.0 / (sample_rate_ * static_cast<double>(oversample_));
    dc_r_ = std::exp(-2.0 * kPi * 7.0 / sample_rate_);
    smooth_a_ = 1.0 - std::exp(-1.0 / (0.005 * sample_rate_));
    lin_pots_dirty_ = true;

    if (oversample_ == 2) {
        up_lpf_.configure(0.22);
        down_lpf_.configure(0.22);
    } else if (oversample_ == 4) {
        up_lpf_.configure(0.11);
        down_lpf_.configure(0.11);
    } else {
        up_lpf_.configure(0.5);
        down_lpf_.configure(0.5);
    }

    if (status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error || num_nodes_ <= 0 || num_nodes_ > kMaxSolverNodes) {
        return false;
    }

    for (const auto& c : net.components) {
        switch (c.type) {
            case CompType::Wire:
                break;
            case CompType::Resistor: {
                int n1 = c.nodes[0], n2 = c.nodes[1];
                if (n1 != n2) {
                    resistors_.push_back({n1, n2, 1.0 / c.value});
                }
                break;
            }
            case CompType::Potentiometer: {
                int n1 = c.nodes[0], nw = c.nodes[1], n3 = c.nodes[2];
                if (!(n1 == nw && nw == n3)) {
                    pots_.push_back({n1, nw, n3, c.value, c.pot_index, c.pot_taper});
                }
                break;
            }
            case CompType::Capacitor: {
                int n1 = c.nodes[0], n2 = c.nodes[1];
                if (n1 != n2) {
                    caps_.push_back({n1, n2, c.value, 2.0 * c.value / dt_, 0.0, 0.0});
                }
                break;
            }
            case CompType::Inductor: {
                int n1 = c.nodes[0], n2 = c.nodes[1];
                if (n1 != n2) {
                    inds_.push_back({n1, n2, c.value, dt_ / (2.0 * c.value), 0.0, 0.0});
                }
                break;
            }
            case CompType::Diode: {
                int na = c.nodes[0], nc = c.nodes[1];
                if (na != nc) {
                    const DiodeParams& dp = lookupDiode(c.model);
                    double nvt = dp.n * kVt;
                    double vcrit = nvt * std::log(nvt / (1.41421356237 * dp.Is));
                    diodes_.push_back({na, nc, dp, vcrit, 0.0});
                }
                break;
            }
            case CompType::BJT: {
                int nc = c.nodes[0], nb = c.nodes[1], ne = c.nodes[2];
                if (!(nc == nb && nb == ne)) {
                    const BJTParams& bp = lookupBJT(c.model);
                    double nvtf = bp.nf * kVt;
                    double nvtr = bp.nr * kVt;
                    double vcrit_f = nvtf * std::log(nvtf / (1.41421356237 * bp.Is));
                    double vcrit_r = nvtr * std::log(nvtr / (1.41421356237 * bp.Is));
                    bjts_.push_back({nc, nb, ne, bp, vcrit_f, vcrit_r, 0.0, 0.0});
                }
                break;
            }
            case CompType::OpAmp: {
                int np = c.nodes[0], nm = c.nodes[1], no = c.nodes[2];
                if (no > 0) {
                    const OpAmpParams& op = lookupOpAmp(c.model);
                    opamps_.push_back({np, nm, no, op, 0.0});
                }
                break;
            }
        }
    }

    // Solve DC operating point to pre-charge capacitors & initialize DC blocker
    solveDC(initial_vcc, initial_pots);
    rebuildStaticLinear(false);
    return true;
}

void MNASolver::setSampleRate(double sample_rate, int oversample_factor) {
    if (oversample_factor != 1 && oversample_factor != 2 && oversample_factor != 4) {
        oversample_factor = 2;
    }
    sample_rate_ = (sample_rate > 1000.0) ? sample_rate : 48000.0;
    oversample_ = oversample_factor;
    dt_ = 1.0 / (sample_rate_ * static_cast<double>(oversample_));
    dc_r_ = std::exp(-2.0 * kPi * 7.0 / sample_rate_);
    smooth_a_ = 1.0 - std::exp(-1.0 / (0.005 * sample_rate_));
    lin_pots_dirty_ = true;

    if (oversample_ == 2) {
        up_lpf_.configure(0.22);
        down_lpf_.configure(0.22);
    } else if (oversample_ == 4) {
        up_lpf_.configure(0.11);
        down_lpf_.configure(0.11);
    } else {
        up_lpf_.configure(0.5);
        down_lpf_.configure(0.5);
    }

    for (auto& c : caps_) {
        c.g_eq = 2.0 * c.c / dt_;
    }
    for (auto& l : inds_) {
        l.g_eq = dt_ / (2.0 * l.l);
    }
    if (num_nodes_ > 0 && status_ != CircuitStatus::ShortedRail && status_ != CircuitStatus::Error) {
        rebuildStaticLinear(false);
    }
}

void MNASolver::rebuildStaticLinear(bool dc_mode) {
    const int n = num_nodes_;
    if (n <= 0) return;
    std::fill(G_static_.begin(), G_static_.begin() + n * n, 0.0);

    // Gmin to ground on every node to guarantee invertibility even on partial breadboards
    for (int i = 0; i < n; ++i) {
        G_static_[static_cast<size_t>(i * n + i)] += kGmin;
    }

    // Battery Norton conductance on VCC node
    if (vcc_node_ > 0) {
        stampG(G_static_.data(), n, vcc_node_, 0, 1.0 / kRvcc);
    }
    // Guitar input source impedance on IN node
    if (in_node_ > 0) {
        stampG(G_static_.data(), n, in_node_, 0, 1.0 / kRinSrc);
    }
    // Output load probe impedance on OUT node
    if (out_node_ > 0) {
        stampG(G_static_.data(), n, out_node_, 0, 1.0 / kRoutLoad);
    }

    // Fixed resistors
    for (const auto& r : resistors_) {
        stampG(G_static_.data(), n, r.n1, r.n2, r.g);
    }

    // Capacitors: open in DC mode (tiny leakage), G_eq = 2C/dt in transient mode
    for (const auto& c : caps_) {
        double g = dc_mode ? 1e-10 : c.g_eq;
        stampG(G_static_.data(), n, c.n1, c.n2, g);
    }

    // Inductors: near-short (1 mOhm) in DC mode, G_eq = dt/(2L) in transient mode
    for (const auto& l : inds_) {
        double g = dc_mode ? 1e3 : l.g_eq;
        stampG(G_static_.data(), n, l.n1, l.n2, g);
    }

    // Op-amp finite input impedance
    for (const auto& op : opamps_) {
        stampG(G_static_.data(), n, op.np, op.nm, 1.0 / op.p.Rin);
    }
}

bool MNASolver::solveLinearSystem(int n, double* A, double* b, double* x) const {
    // Gaussian elimination with partial pivoting on compact N x N matrix
    for (int k = 0; k < n; ++k) {
        int piv = k;
        double max_val = std::fabs(A[k * n + k]);
        for (int i = k + 1; i < n; ++i) {
            double v = std::fabs(A[i * n + k]);
            if (v > max_val) {
                max_val = v;
                piv = i;
            }
        }
        if (max_val < 1e-18 || !std::isfinite(max_val)) {
            return false;
        }
        if (piv != k) {
            double* row_k = A + k * n;
            double* row_p = A + piv * n;
            for (int j = k; j < n; ++j) {
                std::swap(row_k[j], row_p[j]);
            }
            std::swap(b[k], b[piv]);
        }

        const double diag = A[k * n + k];
        const double inv_diag = 1.0 / diag;
        const double* row_k = A + k * n;
        const double bk = b[k];

        for (int i = k + 1; i < n; ++i) {
            double* row_i = A + i * n;
            const double factor = row_i[k] * inv_diag;
            if (factor == 0.0) continue;
            for (int j = k + 1; j < n; ++j) {
                row_i[j] -= factor * row_k[j];
            }
            b[i] -= factor * bk;
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        double sum = b[i];
        const double* row_i = A + i * n;
        for (int j = i + 1; j < n; ++j) {
            sum -= row_i[j] * x[j];
        }
        double xi = sum / row_i[i];
        if (!std::isfinite(xi)) return false;
        x[i] = xi;
    }
    return true;
}

bool MNASolver::solveDC(double vcc_volts, const std::array<double, 4>& pots) {
    const int n = num_nodes_;
    if (n <= 0 || status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error) {
        return false;
    }

    rebuildStaticLinear(true);
    v_sol_.fill(0.0);
    for (auto& d : diodes_) d.vd_prev = 0.0;
    for (auto& q : bjts_) { q.vbe_prev = 0.0; q.vbc_prev = 0.0; }
    for (auto& op : opamps_) op.vdiff_prev = 0.0;

    // 4-step source stepping on VCC guarantees convergence even for high-gain / feedback fuzzes
    constexpr int kSteps = 4;
    for (int step = 1; step <= kSteps; ++step) {
        const double vcc_step = vcc_volts * (static_cast<double>(step) / static_cast<double>(kSteps));

        const int max_iters = isLinearOnly() ? 1 : 60;
        for (int iter = 0; iter < max_iters; ++iter) {
            std::memcpy(A_work_.data(), G_static_.data(), static_cast<size_t>(n * n) * sizeof(double));
            std::fill(b_work_.begin(), b_work_.begin() + n, 0.0);

            if (vcc_node_ > 0) {
                b_work_[static_cast<size_t>(vcc_node_ - 1)] += vcc_step / kRvcc;
            }

            // Stamp potentiometers
            for (const auto& pot : pots_) {
                double alpha = evalPotTaper(pots[static_cast<size_t>(pot.pot_index)], pot.taper);
                double r_min = std::max(1.0, pot.r_total * 1e-4);
                double r1w = std::max(r_min, alpha * pot.r_total);
                double rw3 = std::max(r_min, (1.0 - alpha) * pot.r_total);
                stampG(A_work_.data(), n, pot.n1, pot.nw, 1.0 / r1w);
                stampG(A_work_.data(), n, pot.nw, pot.n3, 1.0 / rw3);
            }

            // Stamp diodes
            for (auto& d : diodes_) {
                double va = (d.na > 0) ? v_sol_[static_cast<size_t>(d.na - 1)] : 0.0;
                double vc = (d.nc > 0) ? v_sol_[static_cast<size_t>(d.nc - 1)] : 0.0;
                double vd = va - vc;
                if (iter > 0) {
                    vd = pnjlim(vd, d.vd_prev, d.p.n * kVt, d.vcrit);
                }
                d.vd_prev = vd;

                double id = 0.0, gd = 0.0;
                evalShockley(vd, d.p.Is, d.p.n, id, gd);
                gd += kGmin;
                id += kGmin * vd;
                double ieq = id - gd * vd;

                stampG(A_work_.data(), n, d.na, d.nc, gd);
                if (d.na > 0) b_work_[static_cast<size_t>(d.na - 1)] -= ieq;
                if (d.nc > 0) b_work_[static_cast<size_t>(d.nc - 1)] += ieq;
            }

            // Stamp BJTs (Ebers-Moll NPN & PNP)
            for (auto& q : bjts_) {
                const double p = q.p.is_pnp ? -1.0 : 1.0;
                double vc = (q.nc > 0) ? v_sol_[static_cast<size_t>(q.nc - 1)] : 0.0;
                double vb = (q.nb > 0) ? v_sol_[static_cast<size_t>(q.nb - 1)] : 0.0;
                double ve = (q.ne > 0) ? v_sol_[static_cast<size_t>(q.ne - 1)] : 0.0;

                double vbe = p * (vb - ve);
                double vbc = p * (vb - vc);
                if (iter > 0) {
                    vbe = pnjlim(vbe, q.vbe_prev, q.p.nf * kVt, q.vcrit_f);
                    vbc = pnjlim(vbc, q.vbc_prev, q.p.nr * kVt, q.vcrit_r);
                }
                q.vbe_prev = vbe;
                q.vbc_prev = vbc;

                double If = 0.0, gf = 0.0, Ir = 0.0, gr = 0.0;
                evalShockley(vbe, q.p.Is, q.p.nf, If, gf);
                evalShockley(vbc, q.p.Is, q.p.nr, Ir, gr);

                const double inv_bf = 1.0 / q.p.Bf;
                const double inv_br = 1.0 / q.p.Br;

                // Collector-base leakage for Ge transistors (flows C->B for NPN, B->C for PNP)
                const double ileak = p * q.p.Icbo;

                // Terminal currents entering device (with gmin across B-E and B-C)
                double Ic = p * (If - Ir - Ir * inv_br) + kGmin * (vc - vb) + ileak;
                double Ie = p * (-If - If * inv_bf + Ir) + kGmin * (ve - vb);
                double Ib = p * (If * inv_bf + Ir * inv_br) + kGmin * (2.0 * vb - vc - ve) - ileak;

                // Jacobian entries J_ij = dI_i / dV_j (independent of sign p since p^2 = 1)
                double Jcc = gr * (1.0 + inv_br) + kGmin;
                double Jcb = gf - gr * (1.0 + inv_br) - kGmin;
                double Jce = -gf;

                double Jec = -gr;
                double Jeb = -gf * (1.0 + inv_bf) + gr - kGmin;
                double Jee = gf * (1.0 + inv_bf) + kGmin;

                double Jbc = -gr * inv_br - kGmin;
                double Jbb = gf * inv_bf + gr * inv_br + 2.0 * kGmin;
                double Jbe = -gf * inv_bf - kGmin;

                auto addA = [&](int r, int c, double val) {
                    if (r > 0 && c > 0) A_work_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
                };
                addA(q.nc, q.nc, Jcc); addA(q.nc, q.nb, Jcb); addA(q.nc, q.ne, Jce);
                addA(q.ne, q.nc, Jec); addA(q.ne, q.nb, Jeb); addA(q.ne, q.ne, Jee);
                addA(q.nb, q.nc, Jbc); addA(q.nb, q.nb, Jbb); addA(q.nb, q.ne, Jbe);

                // RHS = J * V_eff - I(V_eff) using the pnjlim-adjusted junction voltages
                // Note: since J has zero row sum, J * V only depends on (vb - ve) = p*vbe and (vb - vc) = p*vbc!
                double v_b_minus_e = p * vbe;
                double v_b_minus_c = p * vbc;
                double Jv_c = -Jcc * v_b_minus_c - Jce * v_b_minus_e;
                double Jv_e = -Jec * v_b_minus_c - Jee * v_b_minus_e;
                double Jv_b = -Jbc * v_b_minus_c - Jbe * v_b_minus_e;

                if (q.nc > 0) b_work_[static_cast<size_t>(q.nc - 1)] += (Jv_c - Ic);
                if (q.ne > 0) b_work_[static_cast<size_t>(q.ne - 1)] += (Jv_e - Ie);
                if (q.nb > 0) b_work_[static_cast<size_t>(q.nb - 1)] += (Jv_b - Ib);
            }

            // Stamp Op-Amps
            for (auto& op : opamps_) {
                double vp = (op.np > 0) ? v_sol_[static_cast<size_t>(op.np - 1)] : 0.0;
                double vm = (op.nm > 0) ? v_sol_[static_cast<size_t>(op.nm - 1)] : 0.0;
                double vdiff = vp - vm;
                if (iter > 0) {
                    double dv = vdiff - op.vdiff_prev;
                    if (dv > 0.25) vdiff = op.vdiff_prev + 0.25;
                    else if (dv < -0.25) vdiff = op.vdiff_prev - 0.25;
                }
                op.vdiff_prev = vdiff;

                double vh = std::min(op.p.Vheadroom, vcc_step * 0.20);
                double vmin = vh;
                double vmax = std::max(vmin + 0.5, vcc_step - vh);
                double vmid = 0.5 * (vmin + vmax);
                double vswing = 0.5 * (vmax - vmin);
                double x = (op.p.Aol * vdiff) / vswing;
                double th = std::tanh(x);
                double sech2 = std::max(1.0 - th * th, 1e-5);
                double vtarget = vmid + vswing * th;
                double a_eff = op.p.Aol * sech2;

                double go = 1.0 / op.p.Rout;
                int o = op.no;
                A_work_[static_cast<size_t>((o - 1) * n + (o - 1))] += go;
                if (op.np > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.np - 1))] -= go * a_eff;
                if (op.nm > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.nm - 1))] += go * a_eff;
                b_work_[static_cast<size_t>(o - 1)] += go * (vtarget - a_eff * vdiff);
            }

            if (!solveLinearSystem(n, A_work_.data(), b_work_.data(), v_next_.data())) {
                return false;
            }

            double max_diff = 0.0;
            for (int i = 0; i < n; ++i) {
                double diff = std::fabs(v_next_[static_cast<size_t>(i)] - v_sol_[static_cast<size_t>(i)]);
                if (diff > max_diff) max_diff = diff;
                v_sol_[static_cast<size_t>(i)] = v_next_[static_cast<size_t>(i)];
            }
            if (max_diff < 1e-6) break;
        }
    }

    // Pre-charge capacitors and inductors to the solved DC operating point
    for (auto& c : caps_) {
        double v1 = (c.n1 > 0) ? v_sol_[static_cast<size_t>(c.n1 - 1)] : 0.0;
        double v2 = (c.n2 > 0) ? v_sol_[static_cast<size_t>(c.n2 - 1)] : 0.0;
        c.v_prev = v1 - v2;
        c.i_prev = 0.0;
    }
    for (auto& l : inds_) {
        double v1 = (l.n1 > 0) ? v_sol_[static_cast<size_t>(l.n1 - 1)] : 0.0;
        double v2 = (l.n2 > 0) ? v_sol_[static_cast<size_t>(l.n2 - 1)] : 0.0;
        l.v_prev = 0.0;
        l.i_prev = 1e3 * (v1 - v2);
    }

    // Sync DC blocker to quiescent output voltage for click-free startup
    double vout_dc = (out_node_ > 0) ? v_sol_[static_cast<size_t>(out_node_ - 1)] : 0.0;
    dc_x1_ = vout_dc;
    dc_y1_ = 0.0;

    return true;
}

double MNASolver::stepSubsample(double vin_volts, double vcc_volts, const std::array<double, 4>& pots) {
    const int n = num_nodes_;
    if (n <= 0 || status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error) {
        return 0.0;
    }

    // Build base RHS for this time step (sources + reactive element histories)
    double b_base[kMaxSolverNodes];
    std::memset(b_base, 0, static_cast<size_t>(n) * sizeof(double));

    if (vcc_node_ > 0) {
        b_base[vcc_node_ - 1] += vcc_volts / kRvcc;
    }
    if (in_node_ > 0) {
        b_base[in_node_ - 1] += vin_volts / kRinSrc;
    }

    // Capacitor trapezoidal history current: I_hist = G_eq * v_prev + i_prev
    for (const auto& c : caps_) {
        double i_hist = c.g_eq * c.v_prev + c.i_prev;
        if (c.n1 > 0) b_base[c.n1 - 1] += i_hist;
        if (c.n2 > 0) b_base[c.n2 - 1] -= i_hist;
    }

    // Inductor trapezoidal history current: I_eq = i_prev + G_eq * v_prev
    for (const auto& l : inds_) {
        double i_eq = l.i_prev + l.g_eq * l.v_prev;
        if (l.n1 > 0) b_base[l.n1 - 1] -= i_eq;
        if (l.n2 > 0) b_base[l.n2 - 1] += i_eq;
    }

    // Use cached static + potentiometer conductance matrix (only rebuild when pots move)
    bool pots_changed = lin_pots_dirty_;
    if (!pots_changed) {
        for (size_t i = 0; i < 4; ++i) {
            if (std::fabs(pots[i] - pots_cached_[i]) > 1e-6) {
                pots_changed = true;
                break;
            }
        }
    }
    if (pots_changed) {
        std::memcpy(G_lin_pots_.data(), G_static_.data(), static_cast<size_t>(n * n) * sizeof(double));
        for (const auto& pot : pots_) {
            double alpha = evalPotTaper(pots[static_cast<size_t>(pot.pot_index)], pot.taper);
            double r_min = std::max(1.0, pot.r_total * 1e-4);
            double r1w = std::max(r_min, alpha * pot.r_total);
            double rw3 = std::max(r_min, (1.0 - alpha) * pot.r_total);
            stampG(G_lin_pots_.data(), n, pot.n1, pot.nw, 1.0 / r1w);
            stampG(G_lin_pots_.data(), n, pot.nw, pot.n3, 1.0 / rw3);
        }
        pots_cached_ = pots;
        lin_pots_dirty_ = false;
    }

    // Fast path for purely linear circuits (RC filters, passive tone stacks, wire bypass)
    if (isLinearOnly()) {
        std::memcpy(A_work_.data(), G_lin_pots_.data(), static_cast<size_t>(n * n) * sizeof(double));
        std::memcpy(b_work_.data(), b_base, static_cast<size_t>(n) * sizeof(double));
        if (!solveLinearSystem(n, A_work_.data(), b_work_.data(), v_next_.data())) {
            return 0.0;
        }
        std::memcpy(v_sol_.data(), v_next_.data(), static_cast<size_t>(n) * sizeof(double));
        last_iters_ = 1;
    } else {
        // Initialize junction prev voltages from warm-start v_sol_
        for (auto& d : diodes_) {
            double va = (d.na > 0) ? v_sol_[static_cast<size_t>(d.na - 1)] : 0.0;
            double vc = (d.nc > 0) ? v_sol_[static_cast<size_t>(d.nc - 1)] : 0.0;
            d.vd_prev = va - vc;
        }
        for (auto& q : bjts_) {
            const double p = q.p.is_pnp ? -1.0 : 1.0;
            double vc = (q.nc > 0) ? v_sol_[static_cast<size_t>(q.nc - 1)] : 0.0;
            double vb = (q.nb > 0) ? v_sol_[static_cast<size_t>(q.nb - 1)] : 0.0;
            double ve = (q.ne > 0) ? v_sol_[static_cast<size_t>(q.ne - 1)] : 0.0;
            q.vbe_prev = p * (vb - ve);
            q.vbc_prev = p * (vb - vc);
        }
        for (auto& op : opamps_) {
            double vp = (op.np > 0) ? v_sol_[static_cast<size_t>(op.np - 1)] : 0.0;
            double vm = (op.nm > 0) ? v_sol_[static_cast<size_t>(op.nm - 1)] : 0.0;
            op.vdiff_prev = vp - vm;
        }

        constexpr int kMaxNR = 16;
        int iter = 0;
        for (; iter < kMaxNR; ++iter) {
            std::memcpy(A_work_.data(), G_lin_pots_.data(), static_cast<size_t>(n * n) * sizeof(double));
            std::memcpy(b_work_.data(), b_base, static_cast<size_t>(n) * sizeof(double));

            // Stamp nonlinear diodes
            for (auto& d : diodes_) {
                double va = (d.na > 0) ? v_sol_[static_cast<size_t>(d.na - 1)] : 0.0;
                double vc = (d.nc > 0) ? v_sol_[static_cast<size_t>(d.nc - 1)] : 0.0;
                double vd = va - vc;
                if (iter > 0) {
                    vd = pnjlim(vd, d.vd_prev, d.p.n * kVt, d.vcrit);
                }
                d.vd_prev = vd;

                double id = 0.0, gd = 0.0;
                evalShockley(vd, d.p.Is, d.p.n, id, gd);
                gd += kGmin;
                id += kGmin * vd;
                double ieq = id - gd * vd;

                stampG(A_work_.data(), n, d.na, d.nc, gd);
                if (d.na > 0) b_work_[static_cast<size_t>(d.na - 1)] -= ieq;
                if (d.nc > 0) b_work_[static_cast<size_t>(d.nc - 1)] += ieq;
            }

            // Stamp nonlinear BJTs
            for (auto& q : bjts_) {
                const double p = q.p.is_pnp ? -1.0 : 1.0;
                double vc = (q.nc > 0) ? v_sol_[static_cast<size_t>(q.nc - 1)] : 0.0;
                double vb = (q.nb > 0) ? v_sol_[static_cast<size_t>(q.nb - 1)] : 0.0;
                double ve = (q.ne > 0) ? v_sol_[static_cast<size_t>(q.ne - 1)] : 0.0;

                double vbe = p * (vb - ve);
                double vbc = p * (vb - vc);
                if (iter > 0) {
                    vbe = pnjlim(vbe, q.vbe_prev, q.p.nf * kVt, q.vcrit_f);
                    vbc = pnjlim(vbc, q.vbc_prev, q.p.nr * kVt, q.vcrit_r);
                }
                q.vbe_prev = vbe;
                q.vbc_prev = vbc;

                double If = 0.0, gf = 0.0, Ir = 0.0, gr = 0.0;
                evalShockley(vbe, q.p.Is, q.p.nf, If, gf);
                evalShockley(vbc, q.p.Is, q.p.nr, Ir, gr);

                const double inv_bf = 1.0 / q.p.Bf;
                const double inv_br = 1.0 / q.p.Br;
                const double ileak = p * q.p.Icbo;

                double Ic = p * (If - Ir - Ir * inv_br) + kGmin * (vc - vb) + ileak;
                double Ie = p * (-If - If * inv_bf + Ir) + kGmin * (ve - vb);
                double Ib = p * (If * inv_bf + Ir * inv_br) + kGmin * (2.0 * vb - vc - ve) - ileak;

                double Jcc = gr * (1.0 + inv_br) + kGmin;
                double Jcb = gf - gr * (1.0 + inv_br) - kGmin;
                double Jce = -gf;

                double Jec = -gr;
                double Jeb = -gf * (1.0 + inv_bf) + gr - kGmin;
                double Jee = gf * (1.0 + inv_bf) + kGmin;

                double Jbc = -gr * inv_br - kGmin;
                double Jbb = gf * inv_bf + gr * inv_br + 2.0 * kGmin;
                double Jbe = -gf * inv_bf - kGmin;

                auto addA = [&](int r, int c, double val) {
                    if (r > 0 && c > 0) A_work_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
                };
                addA(q.nc, q.nc, Jcc); addA(q.nc, q.nb, Jcb); addA(q.nc, q.ne, Jce);
                addA(q.ne, q.nc, Jec); addA(q.ne, q.nb, Jeb); addA(q.ne, q.ne, Jee);
                addA(q.nb, q.nc, Jbc); addA(q.nb, q.nb, Jbb); addA(q.nb, q.ne, Jbe);

                double v_b_minus_e = p * vbe;
                double v_b_minus_c = p * vbc;
                double Jv_c = -Jcc * v_b_minus_c - Jce * v_b_minus_e;
                double Jv_e = -Jec * v_b_minus_c - Jee * v_b_minus_e;
                double Jv_b = -Jbc * v_b_minus_c - Jbe * v_b_minus_e;

                if (q.nc > 0) b_work_[static_cast<size_t>(q.nc - 1)] += (Jv_c - Ic);
                if (q.ne > 0) b_work_[static_cast<size_t>(q.ne - 1)] += (Jv_e - Ie);
                if (q.nb > 0) b_work_[static_cast<size_t>(q.nb - 1)] += (Jv_b - Ib);
            }

            // Stamp nonlinear Op-Amps
            for (auto& op : opamps_) {
                double vp = (op.np > 0) ? v_sol_[static_cast<size_t>(op.np - 1)] : 0.0;
                double vm = (op.nm > 0) ? v_sol_[static_cast<size_t>(op.nm - 1)] : 0.0;
                double vdiff = vp - vm;
                if (iter > 0) {
                    double dv = vdiff - op.vdiff_prev;
                    if (dv > 0.25) vdiff = op.vdiff_prev + 0.25;
                    else if (dv < -0.25) vdiff = op.vdiff_prev - 0.25;
                }
                op.vdiff_prev = vdiff;

                double vh = std::min(op.p.Vheadroom, vcc_volts * 0.20);
                double vmin = vh;
                double vmax = std::max(vmin + 0.5, vcc_volts - vh);
                double vmid = 0.5 * (vmin + vmax);
                double vswing = 0.5 * (vmax - vmin);
                double x = (op.p.Aol * vdiff) / vswing;
                double th = std::tanh(x);
                double sech2 = std::max(1.0 - th * th, 1e-5);
                double vtarget = vmid + vswing * th;
                double a_eff = op.p.Aol * sech2;

                double go = 1.0 / op.p.Rout;
                int o = op.no;
                A_work_[static_cast<size_t>((o - 1) * n + (o - 1))] += go;
                if (op.np > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.np - 1))] -= go * a_eff;
                if (op.nm > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.nm - 1))] += go * a_eff;
                b_work_[static_cast<size_t>(o - 1)] += go * (vtarget - a_eff * vdiff);
            }

            if (!solveLinearSystem(n, A_work_.data(), b_work_.data(), v_next_.data())) {
                return 0.0;
            }

            double max_diff = 0.0;
            for (int i = 0; i < n; ++i) {
                double vn = v_next_[static_cast<size_t>(i)];
                // Soft numerical clamp against runaway voltages in pathological circuits
                if (vn > 50.0) vn = 50.0;
                else if (vn < -50.0) vn = -50.0;
                double diff = std::fabs(vn - v_sol_[static_cast<size_t>(i)]);
                if (diff > max_diff) max_diff = diff;
                v_sol_[static_cast<size_t>(i)] = vn;
            }
            if (max_diff < 1e-4) {
                ++iter;
                break;
            }
        }
        last_iters_ = iter;
    }

    // Update capacitor & inductor trapezoidal state
    for (auto& c : caps_) {
        double v1 = (c.n1 > 0) ? v_sol_[static_cast<size_t>(c.n1 - 1)] : 0.0;
        double v2 = (c.n2 > 0) ? v_sol_[static_cast<size_t>(c.n2 - 1)] : 0.0;
        double v_now = v1 - v2;
        double i_now = c.g_eq * (v_now - c.v_prev) - c.i_prev;
        c.v_prev = v_now;
        c.i_prev = i_now;
    }
    for (auto& l : inds_) {
        double v1 = (l.n1 > 0) ? v_sol_[static_cast<size_t>(l.n1 - 1)] : 0.0;
        double v2 = (l.n2 > 0) ? v_sol_[static_cast<size_t>(l.n2 - 1)] : 0.0;
        double v_now = v1 - v2;
        double i_now = l.i_prev + l.g_eq * (v_now + l.v_prev);
        l.v_prev = v_now;
        l.i_prev = i_now;
    }

    double vout = (out_node_ > 0) ? v_sol_[static_cast<size_t>(out_node_ - 1)] : 0.0;
    return std::isfinite(vout) ? vout : 0.0;
}

double MNASolver::processSample(double vin_volts,
                                double vcc_target,
                                const std::array<double, 4>& pots_target) {
    if (status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error || num_nodes_ <= 0) {
        return 0.0;
    }

    // Smooth control changes (approx 5ms time constant)
    vcc_smooth_ += smooth_a_ * (vcc_target - vcc_smooth_);
    for (size_t i = 0; i < 4; ++i) {
        pots_smooth_[i] += smooth_a_ * (pots_target[i] - pots_smooth_[i]);
    }

    double vout_raw = 0.0;
    if (oversample_ <= 1) {
        vout_raw = stepSubsample(vin_volts, vcc_smooth_, pots_smooth_);
    } else {
        // Zero-order hold + low-pass upsample -> solve -> anti-alias downsample
        for (int k = 0; k < oversample_; ++k) {
            double vin_up = up_lpf_.process(vin_volts);
            double y_sub = stepSubsample(vin_up, vcc_smooth_, pots_smooth_);
            double y_filt = down_lpf_.process(y_sub);
            if (k == oversample_ - 1) {
                vout_raw = y_filt;
            }
        }
    }

    // AC-couple output via 7 Hz DC blocker
    double y = vout_raw - dc_x1_ + dc_r_ * dc_y1_;
    dc_x1_ = vout_raw;
    dc_y1_ = y;

    if (!std::isfinite(y)) {
        dc_x1_ = dc_y1_ = 0.0;
        return 0.0;
    }
    return y;
}

} // namespace breadboard
