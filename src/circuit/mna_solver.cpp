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
    num_lin_ = 0;
    num_nl_ = 0;
    num_active_b_lin_ = 0;
    num_needed_v_lin_ = 0;
    schur_valid_ = false;
    lu_valid_ = false;
    has_dv_prev_ = false;

    resistors_.clear();
    pots_.clear();
    caps_.clear();
    inds_.clear();
    switches_.clear();
    delays_.clear();
    xfmrs_.clear();
    diodes_.clear();
    bjts_.clear();
    opamps_.clear();
    jfets_.clear();
    mosfets_.clear();
    vactrols_.clear();
    otas_.clear();
    tubes_.clear();

    v_sol_.fill(0.0);
    v_next_.fill(0.0);
    dv_nl_prev_.fill(0.0);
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
            case CompType::Jack:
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
                    diodes_.push_back({na, nc, -1, -1, dp, 1.0 / nvt, vcrit, 0.0, 0.0});
                }
                break;
            }
            case CompType::BJT: {
                int nc = c.nodes[0], nb = c.nodes[1], ne = c.nodes[2];
                if (!(nc == nb && nb == ne)) {
                    const BJTParams& bp = lookupBJT(c.model);
                    double p_sign = bp.is_pnp ? -1.0 : 1.0;
                    double nvtf = bp.nf * kVt;
                    double nvtr = bp.nr * kVt;
                    double vcrit_f = nvtf * std::log(nvtf / (1.41421356237 * bp.Is));
                    double vcrit_r = nvtr * std::log(nvtr / (1.41421356237 * bp.Is));
                    bjts_.push_back({nc, nb, ne, -1, -1, -1, bp, p_sign,
                                     1.0 / nvtf, 1.0 / nvtr, 1.0 / bp.Bf, 1.0 / bp.Br,
                                     p_sign * bp.Icbo, vcrit_f, vcrit_r, 0.0, 0.0, 0.0, 0.0});
                }
                break;
            }
            case CompType::OpAmp: {
                int np = c.nodes[0], nm = c.nodes[1], no = c.nodes[2];
                if (no > 0) {
                    const OpAmpParams& op = lookupOpAmp(c.model);
                    opamps_.push_back({np, nm, no, -1, -1, -1, op, 1.0 / op.Rout, 0.0, 0.0});
                }
                break;
            }
            case CompType::JFET: {
                int nd = c.nodes[0], ng = c.nodes[1], ns = c.nodes[2];
                if (!(nd == ng && ng == ns)) {
                    const JFETParams& jp = lookupJFET(c.model);
                    double nvt = kVt;
                    double vcrit = nvt * std::log(nvt / (1.41421356237 * jp.Is_gate));
                    jfets_.push_back({nd, ng, ns, -1, -1, -1, jp, 1.0 / nvt, vcrit,
                                      0.0, 0.0, 0.0, 0.0, 0.0});
                }
                break;
            }
            case CompType::MOSFET: {
                int nd = c.nodes[0], ng = c.nodes[1], ns = c.nodes[2];
                if (!(nd == ng && ng == ns)) {
                    const MOSFETParams& mp = lookupMOSFET(c.model);
                    double nvt_b = 1.752 * kVt;
                    double vcrit_b = nvt_b * std::log(nvt_b / (1.41421356237 * mp.Is_body));
                    mosfets_.push_back({nd, ng, ns, -1, -1, -1, mp, 1.0 / nvt_b, vcrit_b,
                                        0.0, 0.0, 0.0, 0.0});
                }
                break;
            }
            case CompType::Vactrol: {
                int nr1 = c.nodes[0], nr2 = c.nodes[1];
                int nla = (c.nodes.size() >= 4) ? c.nodes[2] : -1;
                int nlc = (c.nodes.size() >= 4) ? c.nodes[3] : -1;
                if (nr1 != nr2) {
                    const VactrolParams& vp = lookupVactrol(c.model);
                    const DiodeParams lp = lookupDiode("LED_RED");
                    double nvt_l = lp.n * kVt;
                    double vcrit_l = nvt_l * std::log(nvt_l / (1.41421356237 * lp.Is));
                    double g_dark = 1.0 / vp.R_dark;
                    double g_on = 1.0 / vp.R_on;
                    double a_atk = 1.0 - std::exp(-dt_ / vp.tau_atk);
                    double a_rel = 1.0 - std::exp(-dt_ / vp.tau_rel);
                    vactrols_.push_back({nr1, nr2, nla, nlc, -1, -1, -1, -1,
                                         vp, lp, 1.0 / nvt_l, vcrit_l, 0.0, 0.0,
                                         c.pot_index, c.pot_index2, 0.0, 0.0,
                                         g_dark, g_on, g_dark, g_dark, a_atk, a_rel});
                }
                break;
            }
            case CompType::Switch: {
                int nc = c.nodes[0], na = c.nodes[1], nb = c.nodes[2];
                switches_.push_back({nc, na, nb, (c.model == "B"), c.pot_index});
                break;
            }
            case CompType::Delay: {
                int nin = c.nodes[0], nout = c.nodes[1];
                if (nout > 0) {
                    const DelayParams& dp = lookupDelay(c.model);
                    double sr_sub = sample_rate_ * static_cast<double>(oversample_);
                    int buf_len = std::max(64, static_cast<int>(std::ceil((dp.max_ms * 0.001 + 0.02) * sr_sub)));
                    double dc_r = std::exp(-2.0 * kPi * 12.0 / sr_sub);
                    double lp_a = 1.0 - std::exp(-2.0 * kPi * dp.lpf_hz / sr_sub);
                    double init_ms = dp.is_bbd ? 5.0 : (dp.min_ms + 0.4 * (dp.max_ms - dp.min_ms));
                    DynDelay dd;
                    dd.nin = nin;
                    dd.nout = nout;
                    dd.p = dp;
                    dd.pot_rate = c.pot_index;
                    dd.pot_depth = c.pot_index2;
                    dd.g_in = 1.0 / dp.rin;
                    dd.g_out = 1.0 / dp.rout;
                    dd.dc_in_x1 = 0.0;
                    dd.dc_in_y1 = 0.0;
                    dd.dc_r = dc_r;
                    dd.lp1_z = 0.0;
                    dd.lp2_z = 0.0;
                    dd.lp_a = lp_a;
                    dd.lfo_phase = 0.0;
                    dd.delay_samps_smooth = init_ms * 0.001 * sr_sub;
                    dd.v_out_ac = 0.0;
                    dd.write_idx = 0;
                    dd.buf.assign(static_cast<size_t>(buf_len), 0.0f);
                    delays_.push_back(std::move(dd));
                }
                break;
            }
            case CompType::OTA: {
                int np = c.nodes[0], nm = c.nodes[1], no = c.nodes[2];
                int nabc = (c.nodes.size() >= 4) ? c.nodes[3] : -1;
                if (no > 0) {
                    const OTAParams& op = lookupOTA(c.model);
                    const DiodeParams ap = lookupDiode("1N4148");
                    double nvt_a = ap.n * kVt;
                    double vcrit_a = nvt_a * std::log(nvt_a / (1.41421356237 * ap.Is));
                    int pbias = (nabc >= 0) ? -1 : (c.pot_index >= 0 ? c.pot_index : 0);
                    otas_.push_back({np, nm, no, nabc, -1, -1, -1, -1,
                                     op, pbias, ap, 1.0 / nvt_a, vcrit_a,
                                     0.0, 0.0, 0.0, 0.0, 0.0});
                }
                break;
            }
            case CompType::Transformer: {
                const TransformerParams& tp = lookupTransformer(c.model);
                int np1 = c.nodes[0], np2 = c.nodes[1];
                int ns1 = c.nodes[2];
                int nct = (tp.center_tap && c.nodes.size() >= 5) ? c.nodes[3] : -1;
                int ns2 = (tp.center_tap && c.nodes.size() >= 5) ? c.nodes[4] : c.nodes[3];
                if (np1 != np2) {
                    double g_eq_m = dt_ / (2.0 * tp.Lm);
                    xfmrs_.push_back({np1, np2, ns1, nct, ns2, tp, g_eq_m, 0.0, 0.0});
                }
                break;
            }
            case CompType::Tube: {
                int np = c.nodes[0], ng = c.nodes[1], nk = c.nodes[2];
                if (!(np == ng && ng == nk)) {
                    const TubeParams& tp = lookupTube(c.model);
                    double nvt_g = 2.0 * kVt;
                    double vcrit_g = nvt_g * std::log(nvt_g / (1.41421356237 * tp.Is_grid));
                    tubes_.push_back({np, ng, nk, -1, -1, -1, tp, 1.0 / nvt_g, vcrit_g,
                                      0.0, 0.0, 0.0});
                }
                break;
            }
        }
    }

    buildPartition();

    // Solve DC operating point to pre-charge capacitors & initialize DC blocker
    solveDC(initial_vcc, initial_pots);
    rebuildStaticLinear(false);
    rebuildSchur(initial_pots);
    return true;
}

void MNASolver::buildPartition() {
    bool is_nl[kMaxSolverNodes + 1];
    bool has_rhs[kMaxSolverNodes + 1];
    bool need_v[kMaxSolverNodes + 1];
    std::memset(is_nl, 0, sizeof(is_nl));
    std::memset(has_rhs, 0, sizeof(has_rhs));
    std::memset(need_v, 0, sizeof(need_v));

    for (const auto& d : diodes_) {
        if (d.na > 0) is_nl[d.na] = true;
        if (d.nc > 0) is_nl[d.nc] = true;
    }
    for (const auto& q : bjts_) {
        if (q.nc > 0) is_nl[q.nc] = true;
        if (q.nb > 0) is_nl[q.nb] = true;
        if (q.ne > 0) is_nl[q.ne] = true;
    }
    for (const auto& op : opamps_) {
        if (op.np > 0) is_nl[op.np] = true;
        if (op.nm > 0) is_nl[op.nm] = true;
        if (op.no > 0) is_nl[op.no] = true;
    }
    for (const auto& j : jfets_) {
        if (j.nd > 0) is_nl[j.nd] = true;
        if (j.ng > 0) is_nl[j.ng] = true;
        if (j.ns > 0) is_nl[j.ns] = true;
    }
    for (const auto& m : mosfets_) {
        if (m.nd > 0) is_nl[m.nd] = true;
        if (m.ng > 0) is_nl[m.ng] = true;
        if (m.ns > 0) is_nl[m.ns] = true;
    }
    for (const auto& v : vactrols_) {
        if (v.nr1 > 0) is_nl[v.nr1] = true;
        if (v.nr2 > 0) is_nl[v.nr2] = true;
        if (!v.p.is_lfo) {
            if (v.nla > 0) is_nl[v.nla] = true;
            if (v.nlc > 0) is_nl[v.nlc] = true;
        }
    }
    for (const auto& a : otas_) {
        if (a.np > 0) is_nl[a.np] = true;
        if (a.nm > 0) is_nl[a.nm] = true;
        if (a.no > 0) is_nl[a.no] = true;
        if (a.nabc > 0) is_nl[a.nabc] = true;
    }
    for (const auto& t : tubes_) {
        if (t.np > 0) is_nl[t.np] = true;
        if (t.ng > 0) is_nl[t.ng] = true;
        if (t.nk > 0) is_nl[t.nk] = true;
    }

    // Track which nodes can ever receive RHS currents or have voltages read in transient steps
    if (vcc_node_ > 0) has_rhs[vcc_node_] = true;
    if (in_node_ > 0)  has_rhs[in_node_] = true;
    if (out_node_ > 0) need_v[out_node_] = true;
    for (const auto& c : caps_) {
        if (c.n1 > 0) { has_rhs[c.n1] = true; need_v[c.n1] = true; }
        if (c.n2 > 0) { has_rhs[c.n2] = true; need_v[c.n2] = true; }
    }
    for (const auto& l : inds_) {
        if (l.n1 > 0) { has_rhs[l.n1] = true; need_v[l.n1] = true; }
        if (l.n2 > 0) { has_rhs[l.n2] = true; need_v[l.n2] = true; }
    }
    for (const auto& d : delays_) {
        if (d.nin > 0)  need_v[d.nin] = true;
        if (d.nout > 0) has_rhs[d.nout] = true;
    }
    for (const auto& x : xfmrs_) {
        if (x.np1 > 0) { has_rhs[x.np1] = true; need_v[x.np1] = true; }
        if (x.np2 > 0) { has_rhs[x.np2] = true; need_v[x.np2] = true; }
    }

    int orig_to_nl[kMaxSolverNodes + 1];
    std::fill(std::begin(orig_to_nl), std::end(orig_to_nl), -1);

    num_lin_ = 0;
    num_nl_ = 0;
    num_active_b_lin_ = 0;
    num_needed_v_lin_ = 0;
    for (int node = 1; node <= num_nodes_; ++node) {
        if (is_nl[node]) {
            orig_to_nl[node] = num_nl_;
            nl_nodes_[static_cast<size_t>(num_nl_++)] = node;
        } else {
            int lin_idx = num_lin_++;
            lin_nodes_[static_cast<size_t>(lin_idx)] = node;
            if (has_rhs[node]) {
                active_b_lin_[static_cast<size_t>(num_active_b_lin_)] = lin_idx;
                active_b_orig_[static_cast<size_t>(num_active_b_lin_)] = node - 1;
                ++num_active_b_lin_;
            }
            if (need_v[node]) {
                needed_v_lin_[static_cast<size_t>(num_needed_v_lin_)] = lin_idx;
                needed_v_orig_[static_cast<size_t>(num_needed_v_lin_)] = node - 1;
                ++num_needed_v_lin_;
            }
        }
    }

    for (auto& d : diodes_) {
        d.ma = (d.na > 0) ? orig_to_nl[d.na] : -1;
        d.mc = (d.nc > 0) ? orig_to_nl[d.nc] : -1;
    }
    for (auto& q : bjts_) {
        q.mc = (q.nc > 0) ? orig_to_nl[q.nc] : -1;
        q.mb = (q.nb > 0) ? orig_to_nl[q.nb] : -1;
        q.me = (q.ne > 0) ? orig_to_nl[q.ne] : -1;
    }
    for (auto& op : opamps_) {
        op.mp = (op.np > 0) ? orig_to_nl[op.np] : -1;
        op.mm = (op.nm > 0) ? orig_to_nl[op.nm] : -1;
        op.mo = (op.no > 0) ? orig_to_nl[op.no] : -1;
    }
    for (auto& j : jfets_) {
        j.md = (j.nd > 0) ? orig_to_nl[j.nd] : -1;
        j.mg = (j.ng > 0) ? orig_to_nl[j.ng] : -1;
        j.ms = (j.ns > 0) ? orig_to_nl[j.ns] : -1;
    }
    for (auto& m : mosfets_) {
        m.md = (m.nd > 0) ? orig_to_nl[m.nd] : -1;
        m.mg = (m.ng > 0) ? orig_to_nl[m.ng] : -1;
        m.ms = (m.ns > 0) ? orig_to_nl[m.ns] : -1;
    }
    for (auto& v : vactrols_) {
        v.mr1 = (v.nr1 > 0) ? orig_to_nl[v.nr1] : -1;
        v.mr2 = (v.nr2 > 0) ? orig_to_nl[v.nr2] : -1;
        v.mla = (!v.p.is_lfo && v.nla > 0) ? orig_to_nl[v.nla] : -1;
        v.mlc = (!v.p.is_lfo && v.nlc > 0) ? orig_to_nl[v.nlc] : -1;
    }
    for (auto& a : otas_) {
        a.mp = (a.np > 0) ? orig_to_nl[a.np] : -1;
        a.mm = (a.nm > 0) ? orig_to_nl[a.nm] : -1;
        a.mo = (a.no > 0) ? orig_to_nl[a.no] : -1;
        a.mabc = (a.nabc > 0) ? orig_to_nl[a.nabc] : -1;
    }
    for (auto& t : tubes_) {
        t.mp = (t.np > 0) ? orig_to_nl[t.np] : -1;
        t.mg = (t.ng > 0) ? orig_to_nl[t.ng] : -1;
        t.mk = (t.nk > 0) ? orig_to_nl[t.nk] : -1;
    }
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
    has_dv_prev_ = false;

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
    for (auto& v : vactrols_) {
        v.alpha_atk = 1.0 - std::exp(-dt_ / v.p.tau_atk);
        v.alpha_rel = 1.0 - std::exp(-dt_ / v.p.tau_rel);
    }
    for (auto& x : xfmrs_) {
        x.g_eq_m = dt_ / (2.0 * x.p.Lm);
    }
    double sr_sub = sample_rate_ * static_cast<double>(oversample_);
    for (auto& d : delays_) {
        int buf_len = std::max(64, static_cast<int>(std::ceil((d.p.max_ms * 0.001 + 0.02) * sr_sub)));
        if (static_cast<int>(d.buf.size()) != buf_len) {
            d.buf.assign(static_cast<size_t>(buf_len), 0.0f);
            d.write_idx = 0;
        }
        d.dc_r = std::exp(-2.0 * kPi * 12.0 / sr_sub);
        d.lp_a = 1.0 - std::exp(-2.0 * kPi * d.p.lpf_hz / sr_sub);
        double init_ms = d.p.is_bbd ? 5.0 : (d.p.min_ms + 0.4 * (d.p.max_ms - d.p.min_ms));
        d.delay_samps_smooth = init_ms * 0.001 * sr_sub;
    }
    if (num_nodes_ > 0 && status_ != CircuitStatus::ShortedRail && status_ != CircuitStatus::Error) {
        rebuildStaticLinear(false);
        rebuildSchur(pots_smooth_);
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

    // OTA differential input impedance & output conductance
    for (const auto& a : otas_) {
        stampG(G_static_.data(), n, a.np, a.nm, 1.0 / a.p.rin);
        stampG(G_static_.data(), n, a.no, 0, 1.0 / a.p.rout);
    }

    // Delay / BBD IC linear input loading & low-Z output stage
    for (const auto& d : delays_) {
        if (d.nin > 0)  stampG(G_static_.data(), n, d.nin, 0, d.g_in);
        if (d.nout > 0) stampG(G_static_.data(), n, d.nout, 0, d.g_out);
    }

    // Audio Transformers: symmetric passive Norton winding coupling + primary magnetizing inductance
    auto addX = [&](int r, int c, double val) {
        if (r > 0 && c > 0) G_static_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
    };
    auto stampWinding = [&](int p1, int p2, int s1, int s2, double g_c, double ratio) {
        double invN = 1.0 / ratio;
        double g_ps = g_c * invN;
        double g_ss = g_c * invN * invN;
        stampG(G_static_.data(), n, p1, p2, g_c);
        stampG(G_static_.data(), n, s1, s2, g_ss);
        // Symmetric cross coupling: i_p = g_c*(v_p - v_s/N), i_s = -g_c/N*(v_p - v_s/N)
        addX(p1, s1, -g_ps); addX(s1, p1, -g_ps);
        addX(p1, s2, +g_ps); addX(s2, p1, +g_ps);
        addX(p2, s1, +g_ps); addX(s1, p2, +g_ps);
        addX(p2, s2, -g_ps); addX(s2, p2, -g_ps);
    };
    for (const auto& x : xfmrs_) {
        double gm = dc_mode ? 1e3 : x.g_eq_m;
        stampG(G_static_.data(), n, x.np1, x.np2, gm);
        double gc = 1.0 / x.p.Req;
        if (x.p.center_tap && x.nct >= 0) {
            // Split secondary: S1-CT in phase (+N) and CT-S2 in phase (+N) => S1 and S2 are 180 deg opposite w.r.t CT
            stampWinding(x.np1, x.np2, x.ns1, x.nct, gc * 0.5, x.p.ratio);
            stampWinding(x.np1, x.np2, x.nct, x.ns2, gc * 0.5, x.p.ratio);
        } else {
            stampWinding(x.np1, x.np2, x.ns1, x.ns2, gc, x.p.ratio);
        }
    }
}

bool MNASolver::invertAndSolveBlock(int L, int M,
                                    const double* G_LL,
                                    const double* G_LM,
                                    double* G_LL_inv,
                                    double* W) const {
    if (L <= 0) return true;
    const int rhs_cols = L + M;
    // Stack-allocated augmented matrix [G_LL | I_L | G_LM]
    double mat[kMaxSolverNodes * kMaxSolverNodes];
    double rhs[kMaxSolverNodes * kMaxSolverNodes]; // L * (L + M) <= 48 * 48

    std::memcpy(mat, G_LL, static_cast<size_t>(L * L) * sizeof(double));
    for (int i = 0; i < L; ++i) {
        double* r = rhs + i * rhs_cols;
        for (int j = 0; j < L; ++j) r[j] = (i == j) ? 1.0 : 0.0;
        for (int j = 0; j < M; ++j) r[L + j] = G_LM[i * M + j];
    }

    // Gauss-Jordan elimination with partial pivoting
    for (int k = 0; k < L; ++k) {
        int piv = k;
        double max_val = std::fabs(mat[k * L + k]);
        for (int i = k + 1; i < L; ++i) {
            double v = std::fabs(mat[i * L + k]);
            if (v > max_val) {
                max_val = v;
                piv = i;
            }
        }
        if (max_val < 1e-18 || !std::isfinite(max_val)) {
            return false;
        }
        if (piv != k) {
            for (int j = k; j < L; ++j) std::swap(mat[k * L + j], mat[piv * L + j]);
            for (int j = 0; j < rhs_cols; ++j) std::swap(rhs[k * rhs_cols + j], rhs[piv * rhs_cols + j]);
        }

        const double inv_diag = 1.0 / mat[k * L + k];
        double* mat_k = mat + k * L;
        double* rhs_k = rhs + k * rhs_cols;
        for (int j = k; j < L; ++j) mat_k[j] *= inv_diag;
        for (int j = 0; j < rhs_cols; ++j) rhs_k[j] *= inv_diag;

        for (int i = 0; i < L; ++i) {
            if (i == k) continue;
            double* mat_i = mat + i * L;
            const double f = mat_i[k];
            if (f == 0.0) continue;
            double* rhs_i = rhs + i * rhs_cols;
            for (int j = k + 1; j < L; ++j) mat_i[j] -= f * mat_k[j];
            for (int j = 0; j < rhs_cols; ++j) rhs_i[j] -= f * rhs_k[j];
        }
    }

    for (int i = 0; i < L; ++i) {
        const double* r = rhs + i * rhs_cols;
        for (int j = 0; j < L; ++j) G_LL_inv[i * L + j] = r[j];
        for (int j = 0; j < M; ++j) W[i * M + j] = r[L + j];
    }
    return true;
}

bool MNASolver::rebuildSchur(const std::array<double, 4>& pots) {
    const int n = num_nodes_;
    const int L = num_lin_;
    const int M = num_nl_;
    if (n <= 0) return false;

    // Build full linear + potentiometer conductance matrix G_lin_pots_
    std::memcpy(G_lin_pots_.data(), G_static_.data(), static_cast<size_t>(n * n) * sizeof(double));
    for (const auto& pot : pots_) {
        double alpha = evalPotTaper(pots[static_cast<size_t>(pot.pot_index)], pot.taper);
        double r_min = std::max(1.0, pot.r_total * 1e-4);
        double r1w = std::max(r_min, alpha * pot.r_total);
        double rw3 = std::max(r_min, (1.0 - alpha) * pot.r_total);
        stampG(G_lin_pots_.data(), n, pot.n1, pot.nw, 1.0 / r1w);
        stampG(G_lin_pots_.data(), n, pot.nw, pot.n3, 1.0 / rw3);
    }
    for (const auto& sw : switches_) {
        bool pos_b = (sw.pot_index >= 0) ? (pots[static_cast<size_t>(sw.pot_index)] >= 0.5) : sw.default_b;
        stampG(G_lin_pots_.data(), n, sw.nc, sw.na, pos_b ? 1e-9 : 1.0);
        stampG(G_lin_pots_.data(), n, sw.nc, sw.nb, pos_b ? 1.0 : 1e-9);
    }

    // Extract G_LL (L x L), G_LM (L x M), and G_MM (M x M)
    double G_LL[kMaxSolverNodes * kMaxSolverNodes];
    for (int i = 0; i < L; ++i) {
        int ri = lin_nodes_[static_cast<size_t>(i)] - 1;
        const double* row = G_lin_pots_.data() + ri * n;
        for (int j = 0; j < L; ++j) {
            int cj = lin_nodes_[static_cast<size_t>(j)] - 1;
            G_LL[i * L + j] = row[cj];
        }
        for (int j = 0; j < M; ++j) {
            int cj = nl_nodes_[static_cast<size_t>(j)] - 1;
            G_LM_[static_cast<size_t>(i * M + j)] = row[cj];
        }
    }

    if (L > 0) {
        if (!invertAndSolveBlock(L, M, G_LL, G_LM_.data(), G_LL_inv_.data(), W_schur_.data())) {
            schur_valid_ = false;
            lu_valid_ = false;
            return false;
        }
    }

    // S_schur = G_MM - G_LM^T * W_schur  (M x M)
    for (int i = 0; i < M; ++i) {
        int ri = nl_nodes_[static_cast<size_t>(i)] - 1;
        const double* row = G_lin_pots_.data() + ri * n;
        for (int j = 0; j < M; ++j) {
            int cj = nl_nodes_[static_cast<size_t>(j)] - 1;
            double s = row[cj];
            for (int k = 0; k < L; ++k) {
                s -= G_LM_[static_cast<size_t>(k * M + i)] * W_schur_[static_cast<size_t>(k * M + j)];
            }
            S_schur_[static_cast<size_t>(i * M + j)] = s;
        }
    }

    // Build compact sliced Schur matrices for branchless unit-stride hot-loop dot products.
    // Because G_LL is symmetric, G_LM^T * G_LL^{-1} = W_schur^T, so b_red = b_M - W_act_T * b_act.
    const int Kb = num_active_b_lin_;
    const int Kv = num_needed_v_lin_;
    for (int i = 0; i < M; ++i) {
        for (int a = 0; a < Kb; ++a) {
            int lin_j = active_b_lin_[static_cast<size_t>(a)];
            W_act_T_[static_cast<size_t>(i * Kb + a)] = W_schur_[static_cast<size_t>(lin_j * M + i)];
        }
    }
    for (int u = 0; u < Kv; ++u) {
        int lin_k = needed_v_lin_[static_cast<size_t>(u)];
        for (int a = 0; a < Kb; ++a) {
            int lin_j = active_b_lin_[static_cast<size_t>(a)];
            G_inv_sub_[static_cast<size_t>(u * Kb + a)] = G_LL_inv_[static_cast<size_t>(lin_k * L + lin_j)];
        }
        for (int m = 0; m < M; ++m) {
            W_need_[static_cast<size_t>(u * M + m)] = W_schur_[static_cast<size_t>(lin_k * M + m)];
        }
    }

    pots_cached_ = pots;
    lin_pots_dirty_ = false;
    schur_valid_ = true;
    lu_valid_ = false;
    return true;
}

bool MNASolver::solveLinearSystem(int n, double* A, double* b, double* x) const {
    // Gaussian elimination with partial pivoting on compact n x n matrix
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

        const double inv_diag = 1.0 / A[k * n + k];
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

bool MNASolver::luFactor(int n, double* __restrict__ LU, int* __restrict__ perm) const {
    // In-place Doolittle LU factorization (P * A = L * U) storing reciprocal U diagonals
    // and flat permutation array perm[] so luSolve() requires zero swaps or divisions.
    for (int i = 0; i < n; ++i) perm[i] = i;

    for (int k = 0; k < n; ++k) {
        int p = k;
        double max_val = std::fabs(LU[k * n + k]);
        for (int i = k + 1; i < n; ++i) {
            double v = std::fabs(LU[i * n + k]);
            if (v > max_val) {
                max_val = v;
                p = i;
            }
        }
        if (max_val < 1e-18 || !std::isfinite(max_val)) {
            return false;
        }
        if (p != k) {
            std::swap(perm[k], perm[p]);
            double* row_k = LU + k * n;
            double* row_p = LU + p * n;
            for (int j = 0; j < n; ++j) {
                std::swap(row_k[j], row_p[j]);
            }
        }

        double* row_k = LU + k * n;
        const double inv_diag = 1.0 / row_k[k];
        row_k[k] = inv_diag;

        for (int i = k + 1; i < n; ++i) {
            double* row_i = LU + i * n;
            const double factor = row_i[k] * inv_diag;
            row_i[k] = factor;
            if (factor == 0.0) continue;
            for (int j = k + 1; j < n; ++j) {
                row_i[j] -= factor * row_k[j];
            }
        }
    }
    return true;
}

void MNASolver::luSolve(int n, const double* __restrict__ LU, const int* __restrict__ perm,
                        const double* __restrict__ b, double* __restrict__ x) const {
    for (int i = 0; i < n; ++i) x[i] = b[perm[i]];
    // Forward substitution: L * y = P * b (unit lower diagonal)
    for (int i = 1; i < n; ++i) {
        const double* __restrict__ row_i = LU + i * n;
        double sum = x[i];
        for (int j = 0; j < i; ++j) {
            sum -= row_i[j] * x[j];
        }
        x[i] = sum;
    }
    // Back substitution: U * x = y (reciprocal diagonal stored in LU[i*n + i])
    for (int i = n - 1; i >= 0; --i) {
        const double* __restrict__ row_i = LU + i * n;
        double sum = x[i];
        for (int j = i + 1; j < n; ++j) {
            sum -= row_i[j] * x[j];
        }
        x[i] = sum * row_i[i];
    }
}

void MNASolver::luSolveNeg(int n, const double* __restrict__ LU, const int* __restrict__ perm,
                           const double* __restrict__ b, double* __restrict__ x) const {
    for (int i = 0; i < n; ++i) x[i] = -b[perm[i]];
    for (int i = 1; i < n; ++i) {
        const double* __restrict__ row_i = LU + i * n;
        double sum = x[i];
        for (int j = 0; j < i; ++j) {
            sum -= row_i[j] * x[j];
        }
        x[i] = sum;
    }
    for (int i = n - 1; i >= 0; --i) {
        const double* __restrict__ row_i = LU + i * n;
        double sum = x[i];
        for (int j = i + 1; j < n; ++j) {
            sum -= row_i[j] * x[j];
        }
        x[i] = sum * row_i[i];
    }
}

void MNASolver::evalNLResidual(const double* __restrict__ v_nl,
                               const double* __restrict__ b_red,
                               double vcc_volts,
                               const std::array<double, 4>& pots,
                               double* __restrict__ r_out) const {
    const int M = num_nl_;
    const double* __restrict__ S = S_schur_.data();
    // Linear Schur part: r = S_schur * v_nl - b_red
    for (int i = 0; i < M; ++i) {
        const double* __restrict__ s_row = S + i * M;
        double sum = -b_red[i];
        for (int j = 0; j < M; ++j) {
            sum += s_row[j] * v_nl[j];
        }
        r_out[i] = sum;
    }

    // Add nonlinear diode currents leaving each node (with optional Zener reverse breakdown)
    for (const auto& d : diodes_) {
        const double va = (d.ma >= 0) ? v_nl[d.ma] : 0.0;
        const double vc = (d.mc >= 0) ? v_nl[d.mc] : 0.0;
        const double vd = va - vc;
        const double id = evalDiodeI(vd, d.p.Is, d.inv_nvt, d.p.Vz) + kGmin * vd;
        if (d.ma >= 0) r_out[d.ma] += id;
        if (d.mc >= 0) r_out[d.mc] -= id;
    }

    // Add nonlinear BJT currents leaving each terminal
    for (const auto& q : bjts_) {
        const double p = q.p_sign;
        const double vc = (q.mc >= 0) ? v_nl[q.mc] : 0.0;
        const double vb = (q.mb >= 0) ? v_nl[q.mb] : 0.0;
        const double ve = (q.me >= 0) ? v_nl[q.me] : 0.0;

        const double vbe = p * (vb - ve);
        const double vbc = p * (vb - vc);
        const double If = evalShockleyI(vbe, q.p.Is, q.inv_nvtf);
        const double Ir = evalShockleyI(vbc, q.p.Is, q.inv_nvtr);

        const double Ic = p * (If - Ir - Ir * q.inv_br) + kGmin * (vc - vb) + q.ileak;
        const double Ie = p * (-If - If * q.inv_bf + Ir) + kGmin * (ve - vb);
        const double Ib = p * (If * q.inv_bf + Ir * q.inv_br) + kGmin * (2.0 * vb - vc - ve) - q.ileak;

        if (q.mc >= 0) r_out[q.mc] += Ic;
        if (q.me >= 0) r_out[q.me] += Ie;
        if (q.mb >= 0) r_out[q.mb] += Ib;
    }

    // Add nonlinear Op-Amp output stage current: I_out = go * (vo - vtarget(vp - vm))
    for (const auto& op : opamps_) {
        const double vp = (op.mp >= 0) ? v_nl[op.mp] : 0.0;
        const double vm = (op.mm >= 0) ? v_nl[op.mm] : 0.0;
        const double vo = v_nl[op.mo];
        const double vdiff = vp - vm;

        const double vh = std::min(op.p.Vheadroom, vcc_volts * 0.20);
        const double vmin = vh;
        const double vmax = std::max(vmin + 0.5, vcc_volts - vh);
        const double vmid = 0.5 * (vmin + vmax);
        const double vswing = 0.5 * (vmax - vmin);
        const double x = (op.p.Aol * vdiff) / vswing;
        const double th = fastTanh(x);
        const double vtarget = vmid + vswing * th;

        r_out[op.mo] += op.go * (vo - vtarget);
    }

    // Add nonlinear JFET channel + gate-junction currents
    for (const auto& j : jfets_) {
        const double vd = (j.md >= 0) ? v_nl[j.md] : 0.0;
        const double vg = (j.mg >= 0) ? v_nl[j.mg] : 0.0;
        const double vs = (j.ms >= 0) ? v_nl[j.ms] : 0.0;
        const double vgs = vg - vs;
        const double vgd = vg - vd;
        const double vds = vd - vs;

        double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
        evalJFETChannel(vgs, vgd, vds, j.p.Beta, j.p.Vp, j.p.Lambda, ich, gd_ch, gg_ch, gs_ch);
        const double igs = evalShockleyI(vgs, j.p.Is_gate, j.inv_nvt_g);
        const double igd = evalShockleyI(vgd, j.p.Is_gate, j.inv_nvt_g);

        const double Id = ich - igd + kGmin * (2.0 * vd - vg - vs);
        const double Ig = igs + igd + kGmin * (2.0 * vg - vd - vs);
        const double Is = -ich - igs + kGmin * (2.0 * vs - vd - vg);
        if (j.md >= 0) r_out[j.md] += Id;
        if (j.mg >= 0) r_out[j.mg] += Ig;
        if (j.ms >= 0) r_out[j.ms] += Is;
    }

    // Add nonlinear MOSFET channel + intrinsic S->D body diode currents
    for (const auto& m : mosfets_) {
        const double vd = (m.md >= 0) ? v_nl[m.md] : 0.0;
        const double vg = (m.mg >= 0) ? v_nl[m.mg] : 0.0;
        const double vs = (m.ms >= 0) ? v_nl[m.ms] : 0.0;
        const double vgs = vg - vs;
        const double vgd = vg - vd;
        const double vds = vd - vs;

        double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
        evalMOSFETChannel(vgs, vgd, vds, m.p.Kp, m.p.Vth, m.p.Lambda, ich, gd_ch, gg_ch, gs_ch);
        const double ibody = evalShockleyI(vs - vd, m.p.Is_body, m.inv_nvt_b);

        const double Id = ich - ibody + kGmin * (vd - vs);
        const double Ig = kGmin * (vg - vs);
        const double Is = -ich + ibody + kGmin * (vs - vd) + kGmin * (vs - vg);
        if (m.md >= 0) r_out[m.md] += Id;
        if (m.mg >= 0) r_out[m.mg] += Ig;
        if (m.ms >= 0) r_out[m.ms] += Is;
    }

    // Add Vactrol LDR current + (for 4-pin opto) internal LED current
    for (const auto& v : vactrols_) {
        const double vr1 = (v.mr1 >= 0) ? v_nl[v.mr1] : 0.0;
        const double vr2 = (v.mr2 >= 0) ? v_nl[v.mr2] : 0.0;
        const double ildr = v.g_ldr * (vr1 - vr2);
        if (v.mr1 >= 0) r_out[v.mr1] += ildr;
        if (v.mr2 >= 0) r_out[v.mr2] -= ildr;

        if (!v.p.is_lfo) {
            const double vla = (v.mla >= 0) ? v_nl[v.mla] : 0.0;
            const double vlc = (v.mlc >= 0) ? v_nl[v.mlc] : 0.0;
            const double vled = vla - vlc;
            const double iled = evalShockleyI(vled, v.led_p.Is, v.inv_nvt_led) + kGmin * vled;
            if (v.mla >= 0) r_out[v.mla] += iled;
            if (v.mlc >= 0) r_out[v.mlc] -= iled;
        }
    }

    // Add nonlinear OTA currents (CA3080 / LM13700)
    for (const auto& a : otas_) {
        const double vp = (a.mp >= 0) ? v_nl[a.mp] : 0.0;
        const double vm = (a.mm >= 0) ? v_nl[a.mm] : 0.0;
        const double vo = v_nl[a.mo];
        const double vdiff = vp - vm;

        double iabc = 0.0;
        if (a.mabc >= 0) {
            const double vabc = v_nl[a.mabc];
            const double iraw = evalShockleyI(vabc, a.abc_p.Is, a.inv_nvt_abc);
            r_out[a.mabc] += iraw + kGmin * vabc;
            if (iraw > 0.0) {
                iabc = a.p.iabc_max * fastTanh(iraw / a.p.iabc_max);
            }
        } else {
            const double knob = (a.pot_bias >= 0) ? pots[static_cast<size_t>(a.pot_bias)] : 0.5;
            iabc = 12e-6 * fastExp(knob * 3.8);
        }

        const double isrc = a.p.gm_per_a * iabc * a.p.vlin * fastTanh(vdiff / a.p.vlin);
        const double vh = std::min(a.p.vheadroom, vcc_volts * 0.20);
        const double vmin = vh;
        const double vmax = std::max(vmin + 0.5, vcc_volts - vh);
        double iclamp = 0.0;
        if (vo > vmax) iclamp = 0.02 * (vo - vmax);
        else if (vo < vmin) iclamp = 0.02 * (vo - vmin);
        r_out[a.mo] += (-isrc + iclamp);
    }

    // Add nonlinear Vacuum Triode currents (Plate, Grid, Cathode)
    for (const auto& t : tubes_) {
        const double vp = (t.mp >= 0) ? v_nl[t.mp] : 0.0;
        const double vg = (t.mg >= 0) ? v_nl[t.mg] : 0.0;
        const double vk = (t.mk >= 0) ? v_nl[t.mk] : 0.0;
        const double vpk = vp - vk;
        const double vgk = vg - vk;

        double ip = 0.0, gp = 0.0, gg = 0.0, gk = 0.0;
        evalTriodePlate(vpk, vgk, t.p, ip, gp, gg, gk);
        const double ig = evalShockleyI(vgk, t.p.Is_grid, t.inv_nvt_g);

        if (t.mp >= 0) r_out[t.mp] += ip + kGmin * vpk;
        if (t.mg >= 0) r_out[t.mg] += ig + kGmin * vgk;
        if (t.mk >= 0) r_out[t.mk] += -(ip + ig) - kGmin * (vpk + vgk);
    }
}

bool MNASolver::junctionDriftOk(const double* __restrict__ v_nl, double vcc_volts) const {
    // Only conducting junctions (above 0.15V) or unsaturated op-amps alter the Jacobian.
    // Reverse-biased BJT collector swings leave gr == 0 and do not invalidate LU_cache_.
    for (const auto& d : diodes_) {
        const double va = (d.ma >= 0) ? v_nl[d.ma] : 0.0;
        const double vc = (d.mc >= 0) ? v_nl[d.mc] : 0.0;
        const double vd = va - vc;
        if ((vd > 0.15 || d.vd_lu > 0.15) && std::fabs(vd - d.vd_lu) > 0.030) {
            return false;
        }
        if (d.p.Vz > 0.0 && (vd < -(d.p.Vz - 0.5) || d.vd_lu < -(d.p.Vz - 0.5)) &&
            std::fabs(vd - d.vd_lu) > 0.030) {
            return false;
        }
    }
    for (const auto& q : bjts_) {
        const double p = q.p_sign;
        const double vc = (q.mc >= 0) ? v_nl[q.mc] : 0.0;
        const double vb = (q.mb >= 0) ? v_nl[q.mb] : 0.0;
        const double ve = (q.me >= 0) ? v_nl[q.me] : 0.0;
        const double vbe = p * (vb - ve);
        const double vbc = p * (vb - vc);
        if ((vbe > 0.15 || q.vbe_lu > 0.15) && std::fabs(vbe - q.vbe_lu) > 0.030) {
            return false;
        }
        if ((vbc > 0.15 || q.vbc_lu > 0.15) && std::fabs(vbc - q.vbc_lu) > 0.030) {
            return false;
        }
    }
    for (const auto& op : opamps_) {
        const double vp = (op.mp >= 0) ? v_nl[op.mp] : 0.0;
        const double vm = (op.mm >= 0) ? v_nl[op.mm] : 0.0;
        const double vdiff = vp - vm;
        const double vh = std::min(op.p.Vheadroom, vcc_volts * 0.20);
        const double vswing = 0.5 * (std::max(vh + 0.5, vcc_volts - vh) - vh);
        const double x = (op.p.Aol * vdiff) / vswing;
        const double x_lu = (op.p.Aol * op.vdiff_lu) / vswing;
        if ((x > 6.0 && x_lu > 6.0) || (x < -6.0 && x_lu < -6.0)) continue;
        if (std::fabs(x - x_lu) > 0.35) return false;
    }
    for (const auto& j : jfets_) {
        const double vd = (j.md >= 0) ? v_nl[j.md] : 0.0;
        const double vg = (j.mg >= 0) ? v_nl[j.mg] : 0.0;
        const double vs = (j.ms >= 0) ? v_nl[j.ms] : 0.0;
        const double vgs = vg - vs;
        const double vgd = vg - vd;
        const double vds = vd - vs;
        if (std::fabs(vgs - j.vgs_lu) > 0.05 || std::fabs(vgd - j.vgd_lu) > 0.05) return false;
        if (std::fabs(vds - j.vds_lu) > 0.20) return false;
        if ((vgs > 0.20 || j.vgs_lu > 0.20) && std::fabs(vgs - j.vgs_lu) > 0.025) return false;
        if ((vgd > 0.20 || j.vgd_lu > 0.20) && std::fabs(vgd - j.vgd_lu) > 0.025) return false;
    }
    for (const auto& m : mosfets_) {
        const double vd = (m.md >= 0) ? v_nl[m.md] : 0.0;
        const double vg = (m.mg >= 0) ? v_nl[m.mg] : 0.0;
        const double vs = (m.ms >= 0) ? v_nl[m.ms] : 0.0;
        const double vgs = vg - vs;
        const double vds = vd - vs;
        const double vbd = vs - vd;
        if ((vgs > m.p.Vth - 0.3 || m.vgs_lu > m.p.Vth - 0.3) &&
            (std::fabs(vgs - m.vgs_lu) > 0.04 || std::fabs(vds - m.vds_lu) > 0.20)) {
            return false;
        }
        if ((vbd > 0.15 || m.vbd_lu > 0.15) && std::fabs(vbd - m.vbd_lu) > 0.025) return false;
    }
    for (const auto& v : vactrols_) {
        if (std::fabs(v.g_ldr - v.g_ldr_lu) > 0.15 * v.g_ldr_lu + 1e-6) return false;
        if (!v.p.is_lfo) {
            const double vla = (v.mla >= 0) ? v_nl[v.mla] : 0.0;
            const double vlc = (v.mlc >= 0) ? v_nl[v.mlc] : 0.0;
            const double vled = vla - vlc;
            if ((vled > 0.6 || v.vled_lu > 0.6) && std::fabs(vled - v.vled_lu) > 0.030) return false;
        }
    }
    for (const auto& a : otas_) {
        const double vp = (a.mp >= 0) ? v_nl[a.mp] : 0.0;
        const double vm = (a.mm >= 0) ? v_nl[a.mm] : 0.0;
        const double vo = v_nl[a.mo];
        const double vdiff = vp - vm;
        if (std::fabs(vdiff - a.vdiff_lu) > 0.015) return false;
        if (a.mabc >= 0 && std::fabs(v_nl[a.mabc] - a.vabc_lu) > 0.025) return false;
        const double vh = std::min(a.p.vheadroom, vcc_volts * 0.20);
        const double vmin = vh, vmax = std::max(vmin + 0.5, vcc_volts - vh);
        if ((vo > vmax - 0.1 || a.vo_lu > vmax - 0.1 || vo < vmin + 0.1 || a.vo_lu < vmin + 0.1) &&
            std::fabs(vo - a.vo_lu) > 0.05) {
            return false;
        }
    }
    for (const auto& t : tubes_) {
        const double vp = (t.mp >= 0) ? v_nl[t.mp] : 0.0;
        const double vg = (t.mg >= 0) ? v_nl[t.mg] : 0.0;
        const double vk = (t.mk >= 0) ? v_nl[t.mk] : 0.0;
        const double vpk = vp - vk, vgk = vg - vk;
        if (std::fabs(vgk - t.vgk_lu) > 0.04 || std::fabs(vpk - t.vpk_lu) > 0.25) return false;
    }
    return true;
}

bool MNASolver::solveDC(double vcc_volts, const std::array<double, 4>& pots) {
    const int n = num_nodes_;
    if (n <= 0 || status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error) {
        return false;
    }

    rebuildStaticLinear(true);
    lu_valid_ = false;
    has_dv_prev_ = false;
    v_sol_.fill(0.0);
    for (auto& d : diodes_) d.vd_prev = 0.0;
    for (auto& q : bjts_) { q.vbe_prev = 0.0; q.vbc_prev = 0.0; }
    for (auto& op : opamps_) op.vdiff_prev = 0.0;
    for (auto& j : jfets_) { j.vgs_prev = 0.0; j.vgd_prev = 0.0; }
    for (auto& m : mosfets_) { m.vbd_prev = 0.0; }
    for (auto& v : vactrols_) {
        v.vled_prev = 0.0;
        v.lfo_phase = 0.0;
        v.light = v.p.is_lfo ? (0.5 * pots[static_cast<size_t>(v.pot_depth)]) : 0.0;
        double l_eff = v.light * std::sqrt(std::max(0.0, v.light));
        v.g_ldr = v.g_dark + (v.g_on - v.g_dark) * l_eff;
    }
    for (auto& a : otas_) { a.vdiff_prev = 0.0; a.vabc_prev = 0.0; }
    for (auto& t : tubes_) { t.vgk_prev = 0.0; }
    for (auto& d : delays_) {
        d.dc_in_x1 = 0.0;
        d.dc_in_y1 = 0.0;
        d.lp1_z = 0.0;
        d.lp2_z = 0.0;
        d.lfo_phase = 0.0;
        d.v_out_ac = 0.0;
        d.write_idx = 0;
        std::fill(d.buf.begin(), d.buf.end(), 0.0f);
        double init_ms = d.p.is_bbd
            ? 0.5 * (d.p.min_ms + d.p.max_ms)
            : (d.p.min_ms + (d.p.max_ms - d.p.min_ms) * pots[static_cast<size_t>(d.pot_rate)]);
        d.delay_samps_smooth = std::max(1.0, init_ms * 1e-3 / dt_);
    }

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

            // Stamp SPDT switches
            for (const auto& sw : switches_) {
                bool pos_b = (sw.pot_index >= 0) ? (pots[static_cast<size_t>(sw.pot_index)] >= 0.5) : sw.default_b;
                stampG(A_work_.data(), n, sw.nc, sw.na, pos_b ? 1e-9 : 1.0);
                stampG(A_work_.data(), n, sw.nc, sw.nb, pos_b ? 1.0 : 1e-9);
            }

            // Stamp Delay/BBD IC DC mid-rail output bias
            for (const auto& d : delays_) {
                if (d.nout > 0) {
                    b_work_[static_cast<size_t>(d.nout - 1)] += (vcc_step * 0.5) * d.g_out;
                }
            }

            // Stamp diodes (including Zener reverse breakdown)
            for (auto& d : diodes_) {
                double va = (d.na > 0) ? v_sol_[static_cast<size_t>(d.na - 1)] : 0.0;
                double vc = (d.nc > 0) ? v_sol_[static_cast<size_t>(d.nc - 1)] : 0.0;
                double vd = va - vc;
                if (iter > 0) {
                    vd = diodeLim(vd, d.vd_prev, d.p.n * kVt, d.vcrit, d.p.Vz);
                }
                d.vd_prev = vd;

                double id = 0.0, gd = 0.0;
                evalDiode(vd, d.p.Is, d.inv_nvt, d.p.Vz, id, gd);
                gd += kGmin;
                id += kGmin * vd;
                double ieq = id - gd * vd;

                stampG(A_work_.data(), n, d.na, d.nc, gd);
                if (d.na > 0) b_work_[static_cast<size_t>(d.na - 1)] -= ieq;
                if (d.nc > 0) b_work_[static_cast<size_t>(d.nc - 1)] += ieq;
            }

            // Stamp BJTs (Ebers-Moll NPN & PNP)
            for (auto& q : bjts_) {
                const double p = q.p_sign;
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
                evalShockley(vbe, q.p.Is, q.inv_nvtf, If, gf);
                evalShockley(vbc, q.p.Is, q.inv_nvtr, Ir, gr);

                const double inv_bf = q.inv_bf;
                const double inv_br = q.inv_br;
                const double ileak = q.ileak;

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

            // Stamp Op-Amps
            for (auto& op : opamps_) {
                double vp = (op.np > 0) ? v_sol_[static_cast<size_t>(op.np - 1)] : 0.0;
                double vm = (op.nm > 0) ? v_sol_[static_cast<size_t>(op.nm - 1)] : 0.0;
                double vh = std::min(op.p.Vheadroom, vcc_step * 0.20);
                double vmin = vh;
                double vmax = std::max(vmin + 0.5, vcc_step - vh);
                double vmid = 0.5 * (vmin + vmax);
                double vswing = 0.5 * (vmax - vmin);
                double vk = vswing / op.p.Aol;

                double vdiff = vp - vm;
                if (iter > 0) {
                    vdiff = opampLim(vdiff, op.vdiff_prev, vk);
                }
                op.vdiff_prev = vdiff;

                double x = vdiff / vk;
                double th = fastTanh(x);
                double sech2 = std::max(1.0 - th * th, 1e-6);
                double vtarget = vmid + vswing * th;
                double a_eff = op.p.Aol * sech2;

                double go = op.go;
                int o = op.no;
                A_work_[static_cast<size_t>((o - 1) * n + (o - 1))] += go;
                if (op.np > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.np - 1))] -= go * a_eff;
                if (op.nm > 0) A_work_[static_cast<size_t>((o - 1) * n + (op.nm - 1))] += go * a_eff;
                b_work_[static_cast<size_t>(o - 1)] += go * (vtarget - a_eff * vdiff);
            }

            // Stamp JFETs (Shichman-Hodges channel + gate-source & gate-drain p-n junctions)
            for (auto& j : jfets_) {
                double vd = (j.nd > 0) ? v_sol_[static_cast<size_t>(j.nd - 1)] : 0.0;
                double vg = (j.ng > 0) ? v_sol_[static_cast<size_t>(j.ng - 1)] : 0.0;
                double vs = (j.ns > 0) ? v_sol_[static_cast<size_t>(j.ns - 1)] : 0.0;
                double vgs = vg - vs;
                double vgd = vg - vd;
                double vds = vd - vs;

                double vgs_lim = (iter > 0) ? pnjlim(vgs, j.vgs_prev, kVt, j.vcrit_g) : vgs;
                double vgd_lim = (iter > 0) ? pnjlim(vgd, j.vgd_prev, kVt, j.vcrit_g) : vgd;
                j.vgs_prev = vgs_lim;
                j.vgd_prev = vgd_lim;

                double igs = 0.0, ggs = 0.0, igd = 0.0, ggd = 0.0;
                evalShockley(vgs_lim, j.p.Is_gate, j.inv_nvt_g, igs, ggs);
                evalShockley(vgd_lim, j.p.Is_gate, j.inv_nvt_g, igd, ggd);

                double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
                evalJFETChannel(vgs, vgd, vds, j.p.Beta, j.p.Vp, j.p.Lambda, ich, gd_ch, gg_ch, gs_ch);

                auto addA = [&](int r, int c, double val) {
                    if (r > 0 && c > 0) A_work_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
                };
                // Channel Jacobian
                addA(j.nd, j.nd, gd_ch);  addA(j.nd, j.ng, gg_ch);  addA(j.nd, j.ns, gs_ch);
                addA(j.ns, j.nd, -gd_ch); addA(j.ns, j.ng, -gg_ch); addA(j.ns, j.ns, -gs_ch);
                double ieq_ch = ich - (gd_ch * vd + gg_ch * vg + gs_ch * vs);
                if (j.nd > 0) b_work_[static_cast<size_t>(j.nd - 1)] -= ieq_ch;
                if (j.ns > 0) b_work_[static_cast<size_t>(j.ns - 1)] += ieq_ch;

                // Gate junctions + symmetric kGmin
                stampG(A_work_.data(), n, j.ng, j.ns, ggs + kGmin);
                stampG(A_work_.data(), n, j.ng, j.nd, ggd + kGmin);
                stampG(A_work_.data(), n, j.nd, j.ns, kGmin);
                double ieq_gs = igs - ggs * vgs_lim;
                double ieq_gd = igd - ggd * vgd_lim;
                if (j.ng > 0) b_work_[static_cast<size_t>(j.ng - 1)] -= (ieq_gs + ieq_gd);
                if (j.ns > 0) b_work_[static_cast<size_t>(j.ns - 1)] += ieq_gs;
                if (j.nd > 0) b_work_[static_cast<size_t>(j.nd - 1)] += ieq_gd;
            }

            // Stamp MOSFETs (smooth softplus Level-1 channel + intrinsic S->D body diode)
            for (auto& m : mosfets_) {
                double vd = (m.nd > 0) ? v_sol_[static_cast<size_t>(m.nd - 1)] : 0.0;
                double vg = (m.ng > 0) ? v_sol_[static_cast<size_t>(m.ng - 1)] : 0.0;
                double vs = (m.ns > 0) ? v_sol_[static_cast<size_t>(m.ns - 1)] : 0.0;
                double vgs = vg - vs;
                double vgd = vg - vd;
                double vds = vd - vs;
                double vbd = vs - vd;
                double vbd_lim = (iter > 0) ? pnjlim(vbd, m.vbd_prev, 1.752 * kVt, m.vcrit_b) : vbd;
                m.vbd_prev = vbd_lim;

                double ibody = 0.0, gbody = 0.0;
                evalShockley(vbd_lim, m.p.Is_body, m.inv_nvt_b, ibody, gbody);

                double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
                evalMOSFETChannel(vgs, vgd, vds, m.p.Kp, m.p.Vth, m.p.Lambda, ich, gd_ch, gg_ch, gs_ch);

                auto addA = [&](int r, int c, double val) {
                    if (r > 0 && c > 0) A_work_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
                };
                addA(m.nd, m.nd, gd_ch);  addA(m.nd, m.ng, gg_ch);  addA(m.nd, m.ns, gs_ch);
                addA(m.ns, m.nd, -gd_ch); addA(m.ns, m.ng, -gg_ch); addA(m.ns, m.ns, -gs_ch);
                double ieq_ch = ich - (gd_ch * vd + gg_ch * vg + gs_ch * vs);
                if (m.nd > 0) b_work_[static_cast<size_t>(m.nd - 1)] -= ieq_ch;
                if (m.ns > 0) b_work_[static_cast<size_t>(m.ns - 1)] += ieq_ch;

                stampG(A_work_.data(), n, m.ns, m.nd, gbody + kGmin);
                stampG(A_work_.data(), n, m.ng, m.ns, kGmin);
                double ieq_b = ibody - gbody * vbd_lim;
                if (m.ns > 0) b_work_[static_cast<size_t>(m.ns - 1)] -= ieq_b;
                if (m.nd > 0) b_work_[static_cast<size_t>(m.nd - 1)] += ieq_b;
            }

            // Stamp Vactrols (LDR conductance + internal LED for 4-pin optocouplers)
            for (auto& v : vactrols_) {
                stampG(A_work_.data(), n, v.nr1, v.nr2, v.g_ldr);
                if (!v.p.is_lfo) {
                    double vla = (v.nla > 0) ? v_sol_[static_cast<size_t>(v.nla - 1)] : 0.0;
                    double vlc = (v.nlc > 0) ? v_sol_[static_cast<size_t>(v.nlc - 1)] : 0.0;
                    double vled = vla - vlc;
                    if (iter > 0) {
                        vled = pnjlim(vled, v.vled_prev, v.led_p.n * kVt, v.vcrit_led);
                    }
                    v.vled_prev = vled;
                    double iled = 0.0, gled = 0.0;
                    evalShockley(vled, v.led_p.Is, v.inv_nvt_led, iled, gled);
                    gled += kGmin;
                    iled += kGmin * vled;
                    double ieq = iled - gled * vled;
                    stampG(A_work_.data(), n, v.nla, v.nlc, gled);
                    if (v.nla > 0) b_work_[static_cast<size_t>(v.nla - 1)] -= ieq;
                    if (v.nlc > 0) b_work_[static_cast<size_t>(v.nlc - 1)] += ieq;
                }
            }

            // Stamp OTAs (CA3080 / LM13700)
            for (auto& a : otas_) {
                double vp = (a.np > 0) ? v_sol_[static_cast<size_t>(a.np - 1)] : 0.0;
                double vm = (a.nm > 0) ? v_sol_[static_cast<size_t>(a.nm - 1)] : 0.0;
                double vo = v_sol_[static_cast<size_t>(a.no - 1)];
                double vdiff = vp - vm;
                if (iter > 0) {
                    double dv = vdiff - a.vdiff_prev;
                    if (dv > 0.12) vdiff = a.vdiff_prev + 0.12;
                    else if (dv < -0.12) vdiff = a.vdiff_prev - 0.12;
                }
                a.vdiff_prev = vdiff;

                double iabc = 0.0, diabc_dvabc = 0.0, vabc_lim = 0.0;
                if (a.nabc > 0) {
                    double vabc = v_sol_[static_cast<size_t>(a.nabc - 1)];
                    vabc_lim = (iter > 0) ? pnjlim(vabc, a.vabc_prev, a.abc_p.n * kVt, a.vcrit_abc) : vabc;
                    a.vabc_prev = vabc_lim;
                    double iraw = 0.0, graw = 0.0;
                    evalShockley(vabc_lim, a.abc_p.Is, a.inv_nvt_abc, iraw, graw);
                    double g_pin = graw + kGmin;
                    A_work_[static_cast<size_t>((a.nabc - 1) * n + (a.nabc - 1))] += g_pin;
                    b_work_[static_cast<size_t>(a.nabc - 1)] -= (iraw - graw * vabc_lim);
                    if (iraw > 0.0) {
                        double s = fastTanh(iraw / a.p.iabc_max);
                        iabc = a.p.iabc_max * s;
                        diabc_dvabc = (1.0 - s * s) * graw;
                    }
                } else {
                    double knob = (a.pot_bias >= 0) ? pots[static_cast<size_t>(a.pot_bias)] : 0.5;
                    iabc = 12e-6 * fastExp(knob * 3.8);
                }

                double td = fastTanh(vdiff / a.p.vlin);
                double sech2_d = std::max(1.0 - td * td, 1e-6);
                double isrc = a.p.gm_per_a * iabc * a.p.vlin * td;
                double gm_diff = a.p.gm_per_a * iabc * sech2_d;
                double g_abc_out = a.p.gm_per_a * diabc_dvabc * a.p.vlin * td;

                double vh = std::min(a.p.vheadroom, vcc_step * 0.20);
                double vmin = vh;
                double vmax = std::max(vmin + 0.5, vcc_step - vh);
                double g_clamp = 0.0, iclamp = 0.0;
                if (vo > vmax) { g_clamp = 0.02; iclamp = 0.02 * (vo - vmax); }
                else if (vo < vmin) { g_clamp = 0.02; iclamp = 0.02 * (vo - vmin); }

                int o = a.no;
                A_work_[static_cast<size_t>((o - 1) * n + (o - 1))] += g_clamp;
                if (a.np > 0) A_work_[static_cast<size_t>((o - 1) * n + (a.np - 1))] -= gm_diff;
                if (a.nm > 0) A_work_[static_cast<size_t>((o - 1) * n + (a.nm - 1))] += gm_diff;
                if (a.nabc > 0) A_work_[static_cast<size_t>((o - 1) * n + (a.nabc - 1))] -= g_abc_out;
                b_work_[static_cast<size_t>(o - 1)] +=
                    (isrc - gm_diff * vdiff - g_abc_out * vabc_lim) + (g_clamp * vo - iclamp);
            }

            // Stamp Vacuum Triodes (starved-plate 12AU7 / 12AX7 / 6418)
            for (auto& t : tubes_) {
                double vp = (t.np > 0) ? v_sol_[static_cast<size_t>(t.np - 1)] : 0.0;
                double vg = (t.ng > 0) ? v_sol_[static_cast<size_t>(t.ng - 1)] : 0.0;
                double vk = (t.nk > 0) ? v_sol_[static_cast<size_t>(t.nk - 1)] : 0.0;
                double vpk = vp - vk;
                double vgk = vg - vk;
                double vgk_lim = (iter > 0) ? pnjlim(vgk, t.vgk_prev, 2.0 * kVt, t.vcrit_g) : vgk;
                t.vgk_prev = vgk_lim;

                double ip = 0.0, gp = 0.0, gg = 0.0, gk = 0.0;
                evalTriodePlate(vpk, vgk, t.p, ip, gp, gg, gk);
                double ig = 0.0, g_ig = 0.0;
                evalShockley(vgk_lim, t.p.Is_grid, t.inv_nvt_g, ig, g_ig);

                auto addA = [&](int r, int c, double val) {
                    if (r > 0 && c > 0) A_work_[static_cast<size_t>((r - 1) * n + (c - 1))] += val;
                };
                addA(t.np, t.np, gp + kGmin);  addA(t.np, t.ng, gg);  addA(t.np, t.nk, gk - kGmin);
                addA(t.nk, t.np, -gp - kGmin); addA(t.nk, t.ng, -gg); addA(t.nk, t.nk, -gk + kGmin);
                double ieq_p = ip - (gp * vpk + gg * vgk);
                if (t.np > 0) b_work_[static_cast<size_t>(t.np - 1)] -= ieq_p;
                if (t.nk > 0) b_work_[static_cast<size_t>(t.nk - 1)] += ieq_p;

                stampG(A_work_.data(), n, t.ng, t.nk, g_ig + kGmin);
                double ieq_g = ig - g_ig * vgk_lim;
                if (t.ng > 0) b_work_[static_cast<size_t>(t.ng - 1)] -= ieq_g;
                if (t.nk > 0) b_work_[static_cast<size_t>(t.nk - 1)] += ieq_g;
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

    // Pre-charge capacitors, inductors, transformers, and delay input DC blockers to DC operating point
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
    for (auto& x : xfmrs_) {
        double v1 = (x.np1 > 0) ? v_sol_[static_cast<size_t>(x.np1 - 1)] : 0.0;
        double v2 = (x.np2 > 0) ? v_sol_[static_cast<size_t>(x.np2 - 1)] : 0.0;
        x.v_prev = 0.0;
        x.i_prev = 1e3 * (v1 - v2);
    }
    for (auto& d : delays_) {
        double vin_dc = (d.nin > 0) ? v_sol_[static_cast<size_t>(d.nin - 1)] : 0.0;
        d.dc_in_x1 = vin_dc;
        d.dc_in_y1 = 0.0;
    }

    // Sync DC blocker to quiescent output voltage for click-free startup
    double vout_dc = (out_node_ > 0) ? v_sol_[static_cast<size_t>(out_node_ - 1)] : 0.0;
    dc_x1_ = vout_dc;
    dc_y1_ = 0.0;

    return true;
}

double MNASolver::stepSubsample(double vin_volts, double vcc_volts, const std::array<double, 4>& pots) {
    const int n = num_nodes_;
    const int M = num_nl_;
    const int Kb = num_active_b_lin_;
    const int Kv = num_needed_v_lin_;
    if (n <= 0 || status_ == CircuitStatus::ShortedRail || status_ == CircuitStatus::Error) {
        return 0.0;
    }

    // Rebuild Schur complement ONLY when potentiometers, knob-bound switches, or 3-pin OTAs move beyond 5e-4
    bool pots_changed = lin_pots_dirty_ || !schur_valid_;
    if (!pots_changed && (!pots_.empty() || !switches_.empty() || !otas_.empty())) {
        for (size_t i = 0; i < 4; ++i) {
            if (std::fabs(pots[i] - pots_cached_[i]) > 5e-4) {
                pots_changed = true;
                break;
            }
        }
    }
    if (pots_changed) {
        if (!rebuildSchur(pots)) {
            return 0.0;
        }
    }

    // Build full length-N RHS vector for this time step (sources + reactive histories)
    double b_full[kMaxSolverNodes];
    std::memset(b_full, 0, static_cast<size_t>(n) * sizeof(double));

    if (vcc_node_ > 0) {
        b_full[vcc_node_ - 1] += vcc_volts * (1.0 / kRvcc);
    }
    if (in_node_ > 0) {
        b_full[in_node_ - 1] += vin_volts * (1.0 / kRinSrc);
    }

    // Capacitor trapezoidal history current: I_hist = G_eq * v_prev + i_prev
    for (const auto& c : caps_) {
        double i_hist = c.g_eq * c.v_prev + c.i_prev;
        if (c.n1 > 0) b_full[c.n1 - 1] += i_hist;
        if (c.n2 > 0) b_full[c.n2 - 1] -= i_hist;
    }

    // Inductor trapezoidal history current: I_eq = i_prev + G_eq * v_prev
    for (const auto& l : inds_) {
        double i_eq = l.i_prev + l.g_eq * l.v_prev;
        if (l.n1 > 0) b_full[l.n1 - 1] -= i_eq;
        if (l.n2 > 0) b_full[l.n2 - 1] += i_eq;
    }

    // Transformer primary magnetizing inductor trapezoidal history current
    for (const auto& x : xfmrs_) {
        double i_eq = x.i_prev + x.g_eq_m * x.v_prev;
        if (x.np1 > 0) b_full[x.np1 - 1] -= i_eq;
        if (x.np2 > 0) b_full[x.np2 - 1] += i_eq;
    }

    // Delay / BBD IC output voltage source (mid-rail DC bias + delayed AC signal)
    for (const auto& d : delays_) {
        if (d.nout > 0) {
            b_full[d.nout - 1] += (vcc_volts * 0.5 + d.v_out_ac) * d.g_out;
        }
    }

    // Gather compact active linear RHS vector b_act[0..Kb-1]
    double b_act[kMaxSolverNodes];
    for (int a = 0; a < Kb; ++a) {
        b_act[a] = b_full[active_b_orig_[static_cast<size_t>(a)]];
    }

    // Ultra-fast path for purely linear circuits (M == 0): compact matrix-vector product, zero LU!
    if (M == 0) {
        for (int u = 0; u < Kv; ++u) {
            const double* g_row = G_inv_sub_.data() + u * Kb;
            double vk = 0.0;
            for (int a = 0; a < Kb; ++a) {
                vk += g_row[a] * b_act[a];
            }
            v_sol_[static_cast<size_t>(needed_v_orig_[static_cast<size_t>(u)])] = vk;
        }
        last_iters_ = 1;
    } else {
        // Compute reduced Schur RHS ONCE outside Newton-Raphson:
        //   b_red = b_M - W_act_T * b_act  (exact because G_LL is symmetric)
        double b_red[kMaxSolverNodes];
        for (int i = 0; i < M; ++i) {
            const double* wt_row = W_act_T_.data() + i * Kb;
            double sum = b_full[nl_nodes_[static_cast<size_t>(i)] - 1];
            for (int a = 0; a < Kb; ++a) {
                sum -= wt_row[a] * b_act[a];
            }
            b_red[i] = sum;
        }

        // Warm-start reduced nonlinear vector v_nl[0..M-1] via 1st-order linear extrapolation
        double v_nl[kMaxSolverNodes];
        double v_nl_start[kMaxSolverNodes];
        if (has_dv_prev_) {
            for (int i = 0; i < M; ++i) {
                double v0 = v_sol_[static_cast<size_t>(nl_nodes_[static_cast<size_t>(i)] - 1)];
                double d = dv_nl_prev_[static_cast<size_t>(i)];
                if (d > 0.15) d = 0.15;
                else if (d < -0.15) d = -0.15;
                v_nl_start[i] = v0;
                v_nl[i] = v0 + d;
            }
        } else {
            for (int i = 0; i < M; ++i) {
                double v0 = v_sol_[static_cast<size_t>(nl_nodes_[static_cast<size_t>(i)] - 1)];
                v_nl_start[i] = v0;
                v_nl[i] = v0;
            }
        }

        bool converged = false;
        int iter = 0;

        // Phase 1: Try Cached-LU Chord-Newton (O(M^2) solve, zero LU factorization!)
        if (lu_valid_ && (opamps_.empty() || std::fabs(vcc_volts - vcc_lu_cached_) < 1e-3)) {
            double r_vec[kMaxSolverNodes];
            double dv[kMaxSolverNodes];
            double prev_diff = 1e9;
            constexpr int kMaxChord = 4;

            for (int c = 0; c < kMaxChord; ++c) {
                evalNLResidual(v_nl, b_red, vcc_volts, pots, r_vec);
                luSolveNeg(M, LU_cache_.data(), perm_cache_.data(), r_vec, dv);

                double max_diff = 0.0;
                for (int i = 0; i < M; ++i) {
                    double ad = std::fabs(dv[i]);
                    if (ad > max_diff) max_diff = ad;
                }

                if (!std::isfinite(max_diff) || max_diff > 0.08 ||
                    (c > 0 && max_diff > 0.35 * prev_diff && max_diff > 1e-6)) {
                    break;
                }

                for (int i = 0; i < M; ++i) {
                    double vn = v_nl[i] + dv[i];
                    if (vn > 50.0) vn = 50.0;
                    else if (vn < -50.0) vn = -50.0;
                    v_nl[i] = vn;
                }
                ++iter;

                if (max_diff < 1.5e-4) {
                    // On c > 0, verified contraction (<= 0.35) bounds true voltage error < 0.8e-4 V.
                    // On c == 0, accept immediately in 1 iteration if conducting junctions haven't
                    // drifted significantly since LU factorization; else run 1 cheap contraction check.
                    if (c > 0 || junctionDriftOk(v_nl, vcc_volts)) {
                        converged = true;
                        break;
                    }
                }
                prev_diff = max_diff;
            }
        }

        // Phase 2: Exact Full Newton-Raphson with pnjlim & fresh LU factorization
        if (!converged) {
            std::memcpy(v_nl, v_nl_start, static_cast<size_t>(M) * sizeof(double));
            for (auto& d : diodes_) {
                double va = (d.ma >= 0) ? v_nl[d.ma] : 0.0;
                double vc = (d.mc >= 0) ? v_nl[d.mc] : 0.0;
                d.vd_prev = va - vc;
            }
            for (auto& q : bjts_) {
                double vc = (q.mc >= 0) ? v_nl[q.mc] : 0.0;
                double vb = (q.mb >= 0) ? v_nl[q.mb] : 0.0;
                double ve = (q.me >= 0) ? v_nl[q.me] : 0.0;
                q.vbe_prev = q.p_sign * (vb - ve);
                q.vbc_prev = q.p_sign * (vb - vc);
            }
            for (auto& op : opamps_) {
                double vp = (op.mp >= 0) ? v_nl[op.mp] : 0.0;
                double vm = (op.mm >= 0) ? v_nl[op.mm] : 0.0;
                op.vdiff_prev = vp - vm;
            }
            for (auto& j : jfets_) {
                double vd = (j.md >= 0) ? v_nl[j.md] : 0.0;
                double vg = (j.mg >= 0) ? v_nl[j.mg] : 0.0;
                double vs = (j.ms >= 0) ? v_nl[j.ms] : 0.0;
                j.vgs_prev = vg - vs;
                j.vgd_prev = vg - vd;
            }
            for (auto& m : mosfets_) {
                double vd = (m.md >= 0) ? v_nl[m.md] : 0.0;
                double vs = (m.ms >= 0) ? v_nl[m.ms] : 0.0;
                m.vbd_prev = vs - vd;
            }
            for (auto& v : vactrols_) {
                if (!v.p.is_lfo) {
                    double vla = (v.mla >= 0) ? v_nl[v.mla] : 0.0;
                    double vlc = (v.mlc >= 0) ? v_nl[v.mlc] : 0.0;
                    v.vled_prev = vla - vlc;
                }
            }
            for (auto& a : otas_) {
                double vp = (a.mp >= 0) ? v_nl[a.mp] : 0.0;
                double vm = (a.mm >= 0) ? v_nl[a.mm] : 0.0;
                a.vdiff_prev = vp - vm;
                a.vabc_prev = (a.mabc >= 0) ? v_nl[a.mabc] : 0.0;
            }
            for (auto& t : tubes_) {
                double vg = (t.mg >= 0) ? v_nl[t.mg] : 0.0;
                double vk = (t.mk >= 0) ? v_nl[t.mk] : 0.0;
                t.vgk_prev = vg - vk;
            }

            constexpr int kMaxNR = 20;
            for (int nr = 0; nr < kMaxNR; ++nr) {
                std::memcpy(LU_cache_.data(), S_schur_.data(), static_cast<size_t>(M * M) * sizeof(double));
                std::memcpy(b_work_.data(), b_red, static_cast<size_t>(M) * sizeof(double));

                // Stamp nonlinear diodes (including Zener reverse breakdown) directly into M x M
                for (auto& d : diodes_) {
                    double va = (d.ma >= 0) ? v_nl[d.ma] : 0.0;
                    double vc = (d.mc >= 0) ? v_nl[d.mc] : 0.0;
                    double vd = va - vc;
                    if (nr > 0) {
                        vd = diodeLim(vd, d.vd_prev, d.p.n * kVt, d.vcrit, d.p.Vz);
                    }
                    d.vd_prev = vd;
                    d.vd_lu = vd;

                    double id = 0.0, gd = 0.0;
                    evalDiode(vd, d.p.Is, d.inv_nvt, d.p.Vz, id, gd);
                    gd += kGmin;
                    id += kGmin * vd;
                    double ieq = id - gd * vd;

                    stampG0(LU_cache_.data(), M, d.ma, d.mc, gd);
                    if (d.ma >= 0) b_work_[static_cast<size_t>(d.ma)] -= ieq;
                    if (d.mc >= 0) b_work_[static_cast<size_t>(d.mc)] += ieq;
                }

                // Stamp nonlinear BJTs directly into M x M
                for (auto& q : bjts_) {
                    const double p = q.p_sign;
                    double vc = (q.mc >= 0) ? v_nl[q.mc] : 0.0;
                    double vb = (q.mb >= 0) ? v_nl[q.mb] : 0.0;
                    double ve = (q.me >= 0) ? v_nl[q.me] : 0.0;

                    double vbe = p * (vb - ve);
                    double vbc = p * (vb - vc);
                    if (nr > 0) {
                        vbe = pnjlim(vbe, q.vbe_prev, q.p.nf * kVt, q.vcrit_f);
                        vbc = pnjlim(vbc, q.vbc_prev, q.p.nr * kVt, q.vcrit_r);
                    }
                    q.vbe_prev = vbe;
                    q.vbc_prev = vbc;
                    q.vbe_lu = vbe;
                    q.vbc_lu = vbc;

                    double If = 0.0, gf = 0.0, Ir = 0.0, gr = 0.0;
                    evalShockley(vbe, q.p.Is, q.inv_nvtf, If, gf);
                    evalShockley(vbc, q.p.Is, q.inv_nvtr, Ir, gr);

                    const double inv_bf = q.inv_bf;
                    const double inv_br = q.inv_br;
                    const double ileak = q.ileak;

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

                    auto addA0 = [&](int r, int c, double val) {
                        if (r >= 0 && c >= 0) LU_cache_[static_cast<size_t>(r * M + c)] += val;
                    };
                    addA0(q.mc, q.mc, Jcc); addA0(q.mc, q.mb, Jcb); addA0(q.mc, q.me, Jce);
                    addA0(q.me, q.mc, Jec); addA0(q.me, q.mb, Jeb); addA0(q.me, q.me, Jee);
                    addA0(q.mb, q.mc, Jbc); addA0(q.mb, q.mb, Jbb); addA0(q.mb, q.me, Jbe);

                    double v_b_minus_e = p * vbe;
                    double v_b_minus_c = p * vbc;
                    double Jv_c = -Jcc * v_b_minus_c - Jce * v_b_minus_e;
                    double Jv_e = -Jec * v_b_minus_c - Jee * v_b_minus_e;
                    double Jv_b = -Jbc * v_b_minus_c - Jbe * v_b_minus_e;

                    if (q.mc >= 0) b_work_[static_cast<size_t>(q.mc)] += (Jv_c - Ic);
                    if (q.me >= 0) b_work_[static_cast<size_t>(q.me)] += (Jv_e - Ie);
                    if (q.mb >= 0) b_work_[static_cast<size_t>(q.mb)] += (Jv_b - Ib);
                }

                // Stamp nonlinear Op-Amps directly into M x M
                for (auto& op : opamps_) {
                    double vp = (op.mp >= 0) ? v_nl[op.mp] : 0.0;
                    double vm = (op.mm >= 0) ? v_nl[op.mm] : 0.0;
                    double vh = std::min(op.p.Vheadroom, vcc_volts * 0.20);
                    double vmin = vh;
                    double vmax = std::max(vmin + 0.5, vcc_volts - vh);
                    double vmid = 0.5 * (vmin + vmax);
                    double vswing = 0.5 * (vmax - vmin);
                    double vk = vswing / op.p.Aol;

                    double vdiff = vp - vm;
                    if (nr > 0) {
                        vdiff = opampLim(vdiff, op.vdiff_prev, vk);
                    }
                    op.vdiff_prev = vdiff;
                    op.vdiff_lu = vdiff;

                    double x = vdiff / vk;
                    double th = fastTanh(x);
                    double sech2 = std::max(1.0 - th * th, 1e-6);
                    double vtarget = vmid + vswing * th;
                    double a_eff = op.p.Aol * sech2;

                    double go = op.go;
                    int o = op.mo;
                    LU_cache_[static_cast<size_t>(o * M + o)] += go;
                    if (op.mp >= 0) LU_cache_[static_cast<size_t>(o * M + op.mp)] -= go * a_eff;
                    if (op.mm >= 0) LU_cache_[static_cast<size_t>(o * M + op.mm)] += go * a_eff;
                    b_work_[static_cast<size_t>(o)] += go * (vtarget - a_eff * vdiff);
                }

                // Stamp nonlinear JFETs directly into M x M
                for (auto& j : jfets_) {
                    double vd = (j.md >= 0) ? v_nl[j.md] : 0.0;
                    double vg = (j.mg >= 0) ? v_nl[j.mg] : 0.0;
                    double vs = (j.ms >= 0) ? v_nl[j.ms] : 0.0;
                    double vgs = vg - vs;
                    double vgd = vg - vd;
                    double vds = vd - vs;

                    double vgs_lim = (nr > 0) ? pnjlim(vgs, j.vgs_prev, kVt, j.vcrit_g) : vgs;
                    double vgd_lim = (nr > 0) ? pnjlim(vgd, j.vgd_prev, kVt, j.vcrit_g) : vgd;
                    j.vgs_prev = vgs_lim;
                    j.vgd_prev = vgd_lim;
                    j.vgs_lu = vgs;
                    j.vgd_lu = vgd;
                    j.vds_lu = vds;

                    double igs = 0.0, ggs = 0.0, igd = 0.0, ggd = 0.0;
                    evalShockley(vgs_lim, j.p.Is_gate, j.inv_nvt_g, igs, ggs);
                    evalShockley(vgd_lim, j.p.Is_gate, j.inv_nvt_g, igd, ggd);

                    double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
                    evalJFETChannel(vgs, vgd, vds, j.p.Beta, j.p.Vp, j.p.Lambda, ich, gd_ch, gg_ch, gs_ch);

                    auto addA0 = [&](int r, int c, double val) {
                        if (r >= 0 && c >= 0) LU_cache_[static_cast<size_t>(r * M + c)] += val;
                    };
                    addA0(j.md, j.md, gd_ch);  addA0(j.md, j.mg, gg_ch);  addA0(j.md, j.ms, gs_ch);
                    addA0(j.ms, j.md, -gd_ch); addA0(j.ms, j.mg, -gg_ch); addA0(j.ms, j.ms, -gs_ch);
                    double ieq_ch = ich - (gd_ch * vd + gg_ch * vg + gs_ch * vs);
                    if (j.md >= 0) b_work_[static_cast<size_t>(j.md)] -= ieq_ch;
                    if (j.ms >= 0) b_work_[static_cast<size_t>(j.ms)] += ieq_ch;

                    stampG0(LU_cache_.data(), M, j.mg, j.ms, ggs + kGmin);
                    stampG0(LU_cache_.data(), M, j.mg, j.md, ggd + kGmin);
                    stampG0(LU_cache_.data(), M, j.md, j.ms, kGmin);
                    double ieq_gs = igs - ggs * vgs_lim;
                    double ieq_gd = igd - ggd * vgd_lim;
                    if (j.mg >= 0) b_work_[static_cast<size_t>(j.mg)] -= (ieq_gs + ieq_gd);
                    if (j.ms >= 0) b_work_[static_cast<size_t>(j.ms)] += ieq_gs;
                    if (j.md >= 0) b_work_[static_cast<size_t>(j.md)] += ieq_gd;
                }

                // Stamp nonlinear MOSFETs directly into M x M
                for (auto& m : mosfets_) {
                    double vd = (m.md >= 0) ? v_nl[m.md] : 0.0;
                    double vg = (m.mg >= 0) ? v_nl[m.mg] : 0.0;
                    double vs = (m.ms >= 0) ? v_nl[m.ms] : 0.0;
                    double vgs = vg - vs;
                    double vgd = vg - vd;
                    double vds = vd - vs;
                    double vbd = vs - vd;
                    double vbd_lim = (nr > 0) ? pnjlim(vbd, m.vbd_prev, 1.752 * kVt, m.vcrit_b) : vbd;
                    m.vbd_prev = vbd_lim;
                    m.vgs_lu = vgs;
                    m.vds_lu = vds;
                    m.vbd_lu = vbd;

                    double ibody = 0.0, gbody = 0.0;
                    evalShockley(vbd_lim, m.p.Is_body, m.inv_nvt_b, ibody, gbody);

                    double ich = 0.0, gd_ch = 0.0, gg_ch = 0.0, gs_ch = 0.0;
                    evalMOSFETChannel(vgs, vgd, vds, m.p.Kp, m.p.Vth, m.p.Lambda, ich, gd_ch, gg_ch, gs_ch);

                    auto addA0 = [&](int r, int c, double val) {
                        if (r >= 0 && c >= 0) LU_cache_[static_cast<size_t>(r * M + c)] += val;
                    };
                    addA0(m.md, m.md, gd_ch);  addA0(m.md, m.mg, gg_ch);  addA0(m.md, m.ms, gs_ch);
                    addA0(m.ms, m.md, -gd_ch); addA0(m.ms, m.mg, -gg_ch); addA0(m.ms, m.ms, -gs_ch);
                    double ieq_ch = ich - (gd_ch * vd + gg_ch * vg + gs_ch * vs);
                    if (m.md >= 0) b_work_[static_cast<size_t>(m.md)] -= ieq_ch;
                    if (m.ms >= 0) b_work_[static_cast<size_t>(m.ms)] += ieq_ch;

                    stampG0(LU_cache_.data(), M, m.ms, m.md, gbody + kGmin);
                    stampG0(LU_cache_.data(), M, m.mg, m.ms, kGmin);
                    double ieq_b = ibody - gbody * vbd_lim;
                    if (m.ms >= 0) b_work_[static_cast<size_t>(m.ms)] -= ieq_b;
                    if (m.md >= 0) b_work_[static_cast<size_t>(m.md)] += ieq_b;
                }

                // Stamp Vactrols directly into M x M (LDR conductance + internal LED for 4-pin opto)
                for (auto& v : vactrols_) {
                    v.g_ldr_lu = v.g_ldr;
                    stampG0(LU_cache_.data(), M, v.mr1, v.mr2, v.g_ldr);
                    if (!v.p.is_lfo) {
                        double vla = (v.mla >= 0) ? v_nl[v.mla] : 0.0;
                        double vlc = (v.mlc >= 0) ? v_nl[v.mlc] : 0.0;
                        double vled = vla - vlc;
                        if (nr > 0) {
                            vled = pnjlim(vled, v.vled_prev, v.led_p.n * kVt, v.vcrit_led);
                        }
                        v.vled_prev = vled;
                        v.vled_lu = vled;

                        double iled = 0.0, gled = 0.0;
                        evalShockley(vled, v.led_p.Is, v.inv_nvt_led, iled, gled);
                        gled += kGmin;
                        iled += kGmin * vled;
                        double ieq = iled - gled * vled;
                        stampG0(LU_cache_.data(), M, v.mla, v.mlc, gled);
                        if (v.mla >= 0) b_work_[static_cast<size_t>(v.mla)] -= ieq;
                        if (v.mlc >= 0) b_work_[static_cast<size_t>(v.mlc)] += ieq;
                    }
                }

                // Stamp nonlinear OTAs directly into M x M (CA3080 / LM13700)
                for (auto& a : otas_) {
                    double vp = (a.mp >= 0) ? v_nl[a.mp] : 0.0;
                    double vm = (a.mm >= 0) ? v_nl[a.mm] : 0.0;
                    double vo = v_nl[a.mo];
                    double vdiff = vp - vm;
                    if (nr > 0) {
                        double dv = vdiff - a.vdiff_prev;
                        if (dv > 0.12) vdiff = a.vdiff_prev + 0.12;
                        else if (dv < -0.12) vdiff = a.vdiff_prev - 0.12;
                    }
                    a.vdiff_prev = vdiff;
                    a.vdiff_lu = vdiff;
                    a.vo_lu = vo;

                    double iabc = 0.0, diabc_dvabc = 0.0, vabc_lim = 0.0;
                    if (a.mabc >= 0) {
                        double vabc = v_nl[a.mabc];
                        vabc_lim = (nr > 0) ? pnjlim(vabc, a.vabc_prev, a.abc_p.n * kVt, a.vcrit_abc) : vabc;
                        a.vabc_prev = vabc_lim;
                        a.vabc_lu = vabc_lim;
                        double iraw = 0.0, graw = 0.0;
                        evalShockley(vabc_lim, a.abc_p.Is, a.inv_nvt_abc, iraw, graw);
                        double g_pin = graw + kGmin;
                        LU_cache_[static_cast<size_t>(a.mabc * M + a.mabc)] += g_pin;
                        b_work_[static_cast<size_t>(a.mabc)] -= (iraw - graw * vabc_lim);
                        if (iraw > 0.0) {
                            double s = fastTanh(iraw / a.p.iabc_max);
                            iabc = a.p.iabc_max * s;
                            diabc_dvabc = (1.0 - s * s) * graw;
                        }
                    } else {
                        a.vabc_lu = 0.0;
                        double knob = (a.pot_bias >= 0) ? pots[static_cast<size_t>(a.pot_bias)] : 0.5;
                        iabc = 12e-6 * fastExp(knob * 3.8);
                    }

                    double td = fastTanh(vdiff / a.p.vlin);
                    double sech2_d = std::max(1.0 - td * td, 1e-6);
                    double isrc = a.p.gm_per_a * iabc * a.p.vlin * td;
                    double gm_diff = a.p.gm_per_a * iabc * sech2_d;
                    double g_abc_out = a.p.gm_per_a * diabc_dvabc * a.p.vlin * td;

                    double vh = std::min(a.p.vheadroom, vcc_volts * 0.20);
                    double vmin = vh;
                    double vmax = std::max(vmin + 0.5, vcc_volts - vh);
                    double g_clamp = 0.0, iclamp = 0.0;
                    if (vo > vmax) { g_clamp = 0.02; iclamp = 0.02 * (vo - vmax); }
                    else if (vo < vmin) { g_clamp = 0.02; iclamp = 0.02 * (vo - vmin); }

                    int o = a.mo;
                    LU_cache_[static_cast<size_t>(o * M + o)] += g_clamp;
                    if (a.mp >= 0) LU_cache_[static_cast<size_t>(o * M + a.mp)] -= gm_diff;
                    if (a.mm >= 0) LU_cache_[static_cast<size_t>(o * M + a.mm)] += gm_diff;
                    if (a.mabc >= 0) LU_cache_[static_cast<size_t>(o * M + a.mabc)] -= g_abc_out;
                    b_work_[static_cast<size_t>(o)] +=
                        (isrc - gm_diff * vdiff - g_abc_out * vabc_lim) + (g_clamp * vo - iclamp);
                }

                // Stamp nonlinear Vacuum Triodes directly into M x M
                for (auto& t : tubes_) {
                    double vp = (t.mp >= 0) ? v_nl[t.mp] : 0.0;
                    double vg = (t.mg >= 0) ? v_nl[t.mg] : 0.0;
                    double vk = (t.mk >= 0) ? v_nl[t.mk] : 0.0;
                    double vpk = vp - vk;
                    double vgk = vg - vk;
                    double vgk_lim = (nr > 0) ? pnjlim(vgk, t.vgk_prev, 2.0 * kVt, t.vcrit_g) : vgk;
                    t.vgk_prev = vgk_lim;
                    t.vpk_lu = vpk;
                    t.vgk_lu = vgk;

                    double ip = 0.0, gp = 0.0, gg = 0.0, gk = 0.0;
                    evalTriodePlate(vpk, vgk, t.p, ip, gp, gg, gk);
                    double ig = 0.0, g_ig = 0.0;
                    evalShockley(vgk_lim, t.p.Is_grid, t.inv_nvt_g, ig, g_ig);

                    auto addA0 = [&](int r, int c, double val) {
                        if (r >= 0 && c >= 0) LU_cache_[static_cast<size_t>(r * M + c)] += val;
                    };
                    addA0(t.mp, t.mp, gp + kGmin);  addA0(t.mp, t.mg, gg);  addA0(t.mp, t.mk, gk - kGmin);
                    addA0(t.mk, t.mp, -gp - kGmin); addA0(t.mk, t.mg, -gg); addA0(t.mk, t.mk, -gk + kGmin);
                    double ieq_p = ip - (gp * vpk + gg * vgk);
                    if (t.mp >= 0) b_work_[static_cast<size_t>(t.mp)] -= ieq_p;
                    if (t.mk >= 0) b_work_[static_cast<size_t>(t.mk)] += ieq_p;

                    stampG0(LU_cache_.data(), M, t.mg, t.mk, g_ig + kGmin);
                    double ieq_g = ig - g_ig * vgk_lim;
                    if (t.mg >= 0) b_work_[static_cast<size_t>(t.mg)] -= ieq_g;
                    if (t.mk >= 0) b_work_[static_cast<size_t>(t.mk)] += ieq_g;
                }

                if (!luFactor(M, LU_cache_.data(), perm_cache_.data())) {
                    lu_valid_ = false;
                    return 0.0;
                }
                luSolve(M, LU_cache_.data(), perm_cache_.data(), b_work_.data(), v_next_.data());

                vcc_lu_cached_ = vcc_volts;
                lu_valid_ = true;

                double max_diff = 0.0;
                bool finite_ok = true;
                for (int i = 0; i < M; ++i) {
                    double vn = v_next_[static_cast<size_t>(i)];
                    if (!std::isfinite(vn)) { finite_ok = false; break; }
                    if (vn > 50.0) vn = 50.0;
                    else if (vn < -50.0) vn = -50.0;
                    double diff = std::fabs(vn - v_nl[i]);
                    if (diff > max_diff) max_diff = diff;
                    v_nl[i] = vn;
                }
                if (!finite_ok) {
                    lu_valid_ = false;
                    return 0.0;
                }
                ++iter;
                if (max_diff < 2e-4) {
                    converged = true;
                    break;
                }

                // Cheap O(M^2) polishing steps with the freshly factored LU before refactoring again
                if (max_diff < 0.025) {
                    double r_vec[kMaxSolverNodes];
                    double dv[kMaxSolverNodes];
                    double prev_p = max_diff;
                    for (int p = 0; p < 2; ++p) {
                        evalNLResidual(v_nl, b_red, vcc_volts, pots, r_vec);
                        luSolveNeg(M, LU_cache_.data(), perm_cache_.data(), r_vec, dv);

                        double pdiff = 0.0;
                        for (int i = 0; i < M; ++i) {
                            double ad = std::fabs(dv[i]);
                            if (ad > pdiff) pdiff = ad;
                        }
                        if (!std::isfinite(pdiff) || (pdiff > 0.35 * prev_p && pdiff > 1e-6)) break;

                        for (int i = 0; i < M; ++i) {
                            double vn = v_nl[i] + dv[i];
                            if (vn > 50.0) vn = 50.0;
                            else if (vn < -50.0) vn = -50.0;
                            v_nl[i] = vn;
                        }
                        ++iter;
                        if (pdiff < 1.5e-4) {
                            converged = true;
                            break;
                        }
                        prev_p = pdiff;
                    }
                    if (converged) break;
                }
            }
        }
        last_iters_ = iter;

        // Scatter converged nonlinear voltages back into full v_sol_ and record delta for extrapolation
        for (int i = 0; i < M; ++i) {
            dv_nl_prev_[static_cast<size_t>(i)] = v_nl[i] - v_nl_start[i];
            v_sol_[static_cast<size_t>(nl_nodes_[static_cast<size_t>(i)] - 1)] = v_nl[i];
        }
        has_dv_prev_ = true;

        // Exact back-recovery ONLY for linear nodes read by C, L, Delay, Xfmr, or OUT:
        //   v_L[u] = G_inv_sub[u] * b_act - W_need[u] * v_nl
        for (int u = 0; u < Kv; ++u) {
            const double* __restrict__ g_row = G_inv_sub_.data() + u * Kb;
            const double* __restrict__ w_row = W_need_.data() + u * M;
            double vk = 0.0;
            for (int a = 0; a < Kb; ++a) vk += g_row[a] * b_act[a];
            for (int m = 0; m < M; ++m)  vk -= w_row[m] * v_nl[m];
            v_sol_[static_cast<size_t>(needed_v_orig_[static_cast<size_t>(u)])] = vk;
        }
    }

    // Update capacitor, inductor, and transformer magnetizing trapezoidal state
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
    for (auto& x : xfmrs_) {
        double v1 = (x.np1 > 0) ? v_sol_[static_cast<size_t>(x.np1 - 1)] : 0.0;
        double v2 = (x.np2 > 0) ? v_sol_[static_cast<size_t>(x.np2 - 1)] : 0.0;
        double v_now = v1 - v2;
        double i_now = x.i_prev + x.g_eq_m * (v_now + x.v_prev);
        // Protect core against unbounded DC flux runaway while keeping normal AC lossless
        if (x.p.Isat > 0.0) {
            const double i_lim = 2.0 * x.p.Isat;
            if (i_now > i_lim) i_now = i_lim;
            else if (i_now < -i_lim) i_now = -i_lim;
        }
        x.v_prev = v_now;
        x.i_prev = i_now;
    }

    // Update Delay / BBD IC circular buffer, anti-aliasing LPF, and modulated delay line
    for (auto& d : delays_) {
        const int buf_len = static_cast<int>(d.buf.size());
        if (buf_len < 4) continue;

        double vin = (d.nin > 0) ? v_sol_[static_cast<size_t>(d.nin - 1)] : 0.0;
        double x_ac = vin - d.dc_in_x1 + d.dc_r * d.dc_in_y1;
        d.dc_in_x1 = vin;
        d.dc_in_y1 = x_ac;

        // Analog compander / bucket-brigade soft saturation + warm 2-pole anti-aliasing LPF
        double x_sat = d.p.sat_v * fastTanh(x_ac / d.p.sat_v);
        d.lp1_z += d.lp_a * (x_sat - d.lp1_z);
        d.lp2_z += d.lp_a * (d.lp1_z - d.lp2_z);

        d.buf[static_cast<size_t>(d.write_idx)] = static_cast<float>(d.lp2_z);
        d.write_idx = (d.write_idx + 1) % buf_len;

        double target_samps = 1.0;
        if (d.p.is_bbd) {
            const double rate_norm = pots[static_cast<size_t>(d.pot_rate)];
            const double depth = pots[static_cast<size_t>(d.pot_depth)];
            const double rate_hz = 0.18 * fastExp(rate_norm * 3.2);
            d.lfo_phase += 2.0 * kPi * rate_hz * dt_;
            if (d.lfo_phase >= 2.0 * kPi) d.lfo_phase -= 2.0 * kPi;
            const double center_ms = 0.5 * (d.p.min_ms + d.p.max_ms);
            const double span_ms = 0.45 * (d.p.max_ms - d.p.min_ms) * depth;
            const double ms = center_ms + span_ms * std::sin(d.lfo_phase);
            target_samps = ms * 1e-3 / dt_;
            const double sm_a = dt_ / (0.005 + dt_);
            d.delay_samps_smooth += sm_a * (target_samps - d.delay_samps_smooth);
        } else {
            const double time_norm = pots[static_cast<size_t>(d.pot_rate)];
            const double ms = d.p.min_ms + (d.p.max_ms - d.p.min_ms) * time_norm;
            target_samps = ms * 1e-3 / dt_;
            const double sm_a = dt_ / (0.040 + dt_);
            d.delay_samps_smooth += sm_a * (target_samps - d.delay_samps_smooth);
        }

        double ds = d.delay_samps_smooth;
        if (ds < 1.0) ds = 1.0;
        if (ds > static_cast<double>(buf_len - 2)) ds = static_cast<double>(buf_len - 2);

        double rpos = static_cast<double>(d.write_idx) - 1.0 - ds;
        while (rpos < 0.0) rpos += static_cast<double>(buf_len);
        int i0 = static_cast<int>(rpos);
        if (i0 >= buf_len) i0 %= buf_len;
        int i1 = (i0 + 1) % buf_len;
        double frac = rpos - static_cast<double>(i0);
        d.v_out_ac = static_cast<double>(d.buf[static_cast<size_t>(i0)]) * (1.0 - frac)
                   + static_cast<double>(d.buf[static_cast<size_t>(i1)]) * frac;
    }

    // Update Vactrol optical CdS phosphor state (asymmetric attack / release inertia)
    for (auto& v : vactrols_) {
        double target = 0.0;
        if (v.p.is_lfo) {
            const double rate_norm = pots[static_cast<size_t>(v.pot_rate)];
            const double depth = pots[static_cast<size_t>(v.pot_depth)];
            // Exponential rate sweep: 0.5 Hz (CCW) to 12.0 Hz (CW)
            const double rate_hz = 0.5 * fastExp(rate_norm * 3.1780538303479458);
            v.lfo_phase += 2.0 * kPi * rate_hz * dt_;
            if (v.lfo_phase >= 2.0 * kPi) v.lfo_phase -= 2.0 * kPi;
            target = depth * 0.5 * (1.0 + std::sin(v.lfo_phase));
        } else {
            const double vla = (v.nla > 0) ? v_sol_[static_cast<size_t>(v.nla - 1)] : 0.0;
            const double vlc = (v.nlc > 0) ? v_sol_[static_cast<size_t>(v.nlc - 1)] : 0.0;
            const double iled = evalShockleyI(vla - vlc, v.led_p.Is, v.inv_nvt_led);
            if (iled > 0.0) {
                target = iled / (iled + v.p.I_led_ref);
            }
        }
        const double alpha = (target > v.light) ? v.alpha_atk : v.alpha_rel;
        v.light += alpha * (target - v.light);
        if (v.light < 0.0) v.light = 0.0;
        else if (v.light > 1.0) v.light = 1.0;
        const double l_eff = v.light * std::sqrt(v.light);
        v.g_ldr = v.g_dark + (v.g_on - v.g_dark) * l_eff;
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

    // Smooth control changes (approx 5ms time constant) with clean target snap
    double dvcc = vcc_target - vcc_smooth_;
    vcc_smooth_ = (std::fabs(dvcc) < 1e-4) ? vcc_target : (vcc_smooth_ + smooth_a_ * dvcc);
    for (size_t i = 0; i < 4; ++i) {
        double dp = pots_target[i] - pots_smooth_[i];
        pots_smooth_[i] = (std::fabs(dp) < 1e-4) ? pots_target[i] : (pots_smooth_[i] + smooth_a_ * dp);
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
