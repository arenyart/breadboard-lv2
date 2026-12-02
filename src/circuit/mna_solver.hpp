#pragma once

#include "components.hpp"
#include "netlist.hpp"
#include <array>
#include <cstdint>
#include <vector>

namespace breadboard {

constexpr int kMaxSolverNodes = 48;

struct LinearResistor {
    int n1, n2;
    double g; // 1/R
};

struct DynPotentiometer {
    int n1, nw, n3;
    double r_total;
    int pot_index; // 0..3
    PotTaper taper;
};

struct DynCapacitor {
    int n1, n2;
    double c;
    double g_eq;
    double v_prev;
    double i_prev;
};

struct DynInductor {
    int n1, n2;
    double l;
    double g_eq;
    double v_prev;
    double i_prev;
};

struct NLDiode {
    int na, nc;       // original 1-based nodes (0 = GND)
    int ma, mc;       // reduced 0-based nonlinear indices (-1 = GND)
    DiodeParams p;
    double inv_nvt;
    double vcrit;
    double vd_prev;
    double vd_lu;
};

struct NLBJT {
    int nc, nb, ne;   // original 1-based nodes (0 = GND)
    int mc, mb, me;   // reduced 0-based nonlinear indices (-1 = GND)
    BJTParams p;
    double p_sign;
    double inv_nvtf;
    double inv_nvtr;
    double inv_bf;
    double inv_br;
    double ileak;
    double vcrit_f;
    double vcrit_r;
    double vbe_prev;
    double vbc_prev;
    double vbe_lu;
    double vbc_lu;
};

struct NLOpAmp {
    int np, nm, no;   // original 1-based nodes (0 = GND)
    int mp, mm, mo;   // reduced 0-based nonlinear indices (-1 = GND)
    OpAmpParams p;
    double go;
    double vdiff_prev;
    double vdiff_lu;
};

struct NLJFET {
    int nd, ng, ns;   // original 1-based nodes (0 = GND)
    int md, mg, ms;   // reduced 0-based nonlinear indices (-1 = GND)
    JFETParams p;
    double inv_nvt_g;
    double vcrit_g;
    double vgs_prev;
    double vgd_prev;
    double vgs_lu;
    double vgd_lu;
    double vds_lu;
};

struct NLMOSFET {
    int nd, ng, ns;   // original 1-based nodes (0 = GND)
    int md, mg, ms;   // reduced 0-based nonlinear indices (-1 = GND)
    MOSFETParams p;
    double inv_nvt_b;
    double vcrit_b;
    double vbd_prev;
    double vgs_lu;
    double vds_lu;
    double vbd_lu;
};

struct NLVactrol {
    int nr1, nr2;     // original 1-based LDR nodes (0 = GND)
    int nla, nlc;     // original 1-based LED nodes (0 = GND, -1 if LFO mode)
    int mr1, mr2;     // reduced 0-based LDR indices (-1 = GND)
    int mla, mlc;     // reduced 0-based LED indices (-1 = GND or LFO mode)
    VactrolParams p;
    DiodeParams led_p;
    double inv_nvt_led;
    double vcrit_led;
    double vled_prev;
    double vled_lu;
    int pot_rate;     // 0..3 for OPTO_LFO rate
    int pot_depth;    // 0..3 for OPTO_LFO depth
    double lfo_phase;
    double light;     // 0..1 optical illumination state
    double g_dark;
    double g_on;
    double g_ldr;
    double g_ldr_lu;
    double alpha_atk;
    double alpha_rel;
};

struct DynSwitch {
    int nc, na, nb;   // original 1-based nodes (Com, ThrowA, ThrowB)
    bool default_b;   // static position when pot_index < 0
    int pot_index;    // -1 = static, 0..3 = knob-controlled (>= 0.5 -> B)
};

struct DynDelay {
    int nin, nout;    // original 1-based nodes (0 = GND)
    DelayParams p;
    int pot_rate;     // 0..3 (Time for PT2399, Rate for MN3005)
    int pot_depth;    // 0..3 (Depth for MN3005)
    double g_in;
    double g_out;
    double dc_in_x1;
    double dc_in_y1;
    double dc_r;
    double lp1_z;     // 2-pole warm anti-aliasing filter state (input)
    double lp2_z;
    double lp_a;      // 1-pole alpha at subsample rate
    double lfo_phase;
    double delay_samps_smooth;
    double v_out_ac;  // Delayed AC voltage driven onto nout
    int write_idx;
    std::vector<float> buf;
};

struct DynTransformer {
    int np1, np2;     // Primary winding nodes
    int ns1, nct, ns2;// Secondary winding nodes (nct = -1 for 4-pin non-CT)
    TransformerParams p;
    double g_eq_m;    // Trapezoidal magnetizing conductance dt / (2 * Lm)
    double v_prev;    // Primary voltage state for magnetizing inductor
    double i_prev;    // Magnetizing current state
};

struct NLOTA {
    int np, nm, no, nabc; // original 1-based nodes (nabc = -1 for 3-pin knob mode)
    int mp, mm, mo, mabc; // reduced 0-based nonlinear indices (-1 = GND/unused)
    OTAParams p;
    int pot_bias;         // 0..3 for 3-pin mode, -1 for 4-pin real Iabc pin
    DiodeParams abc_p;
    double inv_nvt_abc;
    double vcrit_abc;
    double vdiff_prev;
    double vabc_prev;
    double vdiff_lu;
    double vabc_lu;
    double vo_lu;
};

struct NLTube {
    int np, ng, nk;   // original 1-based Plate, Grid, Cathode
    int mp, mg, mk;   // reduced 0-based nonlinear indices (-1 = GND)
    TubeParams p;
    double inv_nvt_g;
    double vcrit_g;
    double vgk_prev;
    double vpk_lu;
    double vgk_lu;
};

// Simple 2nd-order Butterworth low-pass biquad for oversampling anti-aliasing
struct BiquadLPF {
    double b0 = 1.0, b1 = 0.0, b2 = 0.0;
    double a1 = 0.0, a2 = 0.0;
    double z1 = 0.0, z2 = 0.0;

    void configure(double fc_norm);
    void reset() { z1 = z2 = 0.0; }
    inline double process(double x) {
        double y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
};

class MNASolver {
public:
    MNASolver();

    // Compile netlist, configure sample rate & oversampling, and solve initial DC bias point.
    // Safe to call on a background LV2 Worker thread before swapping into the audio thread.
    bool compile(const CompiledNetlist& net,
                 double sample_rate,
                 int oversample_factor,
                 double initial_vcc,
                 const std::array<double, 4>& initial_pots);

    // Update oversampling factor or sample rate on an already-compiled circuit
    void setSampleRate(double sample_rate, int oversample_factor);

    // Process one audio sample at base sample rate (real-time safe: zero allocations)
    double processSample(double vin_volts,
                         double vcc_target,
                         const std::array<double, 4>& pots_target);

    // Direct DC operating point solver (also useful for tests/inspection)
    bool solveDC(double vcc_volts, const std::array<double, 4>& pots);

    // Diagnostics
    CircuitStatus status() const { return status_; }
    int numNodes() const { return num_nodes_; }
    int numNonlinearNodes() const { return num_nl_; }
    int inNode() const { return in_node_; }
    int outNode() const { return out_node_; }
    int vccNode() const { return vcc_node_; }
    double nodeVoltage(int node) const {
        if (node <= 0 || node > num_nodes_) return 0.0;
        return v_sol_[static_cast<size_t>(node - 1)];
    }
    bool isLinearOnly() const {
        return diodes_.empty() && bjts_.empty() && opamps_.empty() &&
               jfets_.empty() && mosfets_.empty() && vactrols_.empty() &&
               otas_.empty() && tubes_.empty();
    }
    int lastIterations() const { return last_iters_; }

private:
    void rebuildStaticLinear(bool dc_mode);
    void buildPartition();
    bool rebuildSchur(const std::array<double, 4>& pots);
    double stepSubsample(double vin_volts, double vcc_volts, const std::array<double, 4>& pots);
    void evalNLResidual(const double* __restrict__ v_nl,
                        const double* __restrict__ b_red,
                        double vcc_volts,
                        const std::array<double, 4>& pots,
                        double* __restrict__ r_out) const;
    bool junctionDriftOk(const double* __restrict__ v_nl, double vcc_volts) const;
    bool solveLinearSystem(int n, double* A, double* b, double* x) const;
    bool luFactor(int n, double* __restrict__ LU, int* __restrict__ perm) const;
    void luSolve(int n, const double* __restrict__ LU, const int* __restrict__ perm,
                 const double* __restrict__ b, double* __restrict__ x) const;
    void luSolveNeg(int n, const double* __restrict__ LU, const int* __restrict__ perm,
                    const double* __restrict__ b, double* __restrict__ x) const;
    bool invertAndSolveBlock(int L, int M, const double* G_LL, const double* G_LM,
                             double* G_LL_inv, double* W) const;

    inline void stampG(double* A, int n, int a, int b, double g) const {
        if (a > 0) A[(a - 1) * n + (a - 1)] += g;
        if (b > 0) A[(b - 1) * n + (b - 1)] += g;
        if (a > 0 && b > 0) {
            A[(a - 1) * n + (b - 1)] -= g;
            A[(b - 1) * n + (a - 1)] -= g;
        }
    }

    inline void stampG0(double* A, int m, int a, int b, double g) const {
        if (a >= 0) A[a * m + a] += g;
        if (b >= 0) A[b * m + b] += g;
        if (a >= 0 && b >= 0) {
            A[a * m + b] -= g;
            A[b * m + a] -= g;
        }
    }

    CircuitStatus status_ = CircuitStatus::OpenPath;
    int num_nodes_ = 0;
    int vcc_node_ = -1;
    int in_node_ = -1;
    int out_node_ = -1;

    // Exact Schur Complement partition: N = num_lin_ + num_nl_
    int num_lin_ = 0;
    int num_nl_ = 0;
    std::array<int, kMaxSolverNodes> lin_nodes_{}; // 0..L-1 -> 1-based original node
    std::array<int, kMaxSolverNodes> nl_nodes_{};  // 0..M-1 -> 1-based original node

    // Compact active/needed linear subcircuit index lists (skip pure passive resistor nodes)
    int num_active_b_lin_ = 0;
    int num_needed_v_lin_ = 0;
    std::array<int, kMaxSolverNodes> active_b_lin_{};  // 0..Kb-1 -> 0..L-1 linear index
    std::array<int, kMaxSolverNodes> active_b_orig_{}; // 0..Kb-1 -> 0..N-1 original index
    std::array<int, kMaxSolverNodes> needed_v_lin_{};  // 0..Kv-1 -> 0..L-1 linear index
    std::array<int, kMaxSolverNodes> needed_v_orig_{}; // 0..Kv-1 -> 0..N-1 original index
    bool schur_valid_ = false;

    double sample_rate_ = 48000.0;
    int oversample_ = 2;
    double dt_ = 1.0 / 96000.0;

    // Realistic pedal interface impedances
    static constexpr double kRvcc = 2.0;        // 9V battery/supply internal resistance (Ohm)
    static constexpr double kRinSrc = 2200.0;   // Guitar pickup / input source impedance (Ohm)
    static constexpr double kRoutLoad = 1e6;    // Output probe / amp input impedance (Ohm)

    std::vector<LinearResistor> resistors_;
    std::vector<DynPotentiometer> pots_;
    std::vector<DynCapacitor> caps_;
    std::vector<DynInductor> inds_;
    std::vector<DynSwitch> switches_;
    std::vector<DynDelay> delays_;
    std::vector<DynTransformer> xfmrs_;
    std::vector<NLDiode> diodes_;
    std::vector<NLBJT> bjts_;
    std::vector<NLOpAmp> opamps_;
    std::vector<NLJFET> jfets_;
    std::vector<NLMOSFET> mosfets_;
    std::vector<NLVactrol> vactrols_;
    std::vector<NLOTA> otas_;
    std::vector<NLTube> tubes_;

    // Precomputed static conductance matrix (flattened N*N)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_static_{};
    // Cached static + potentiometer conductance matrix (rebuilt only when pots move)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_lin_pots_{};
    // Precomputed Schur complement blocks (rebuilt only when pots move)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_LL_inv_{}; // L x L
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_LM_{};     // L x M
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> W_schur_{};  // L x M = G_LL^{-1} * G_LM
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> S_schur_{};  // M x M = G_MM - G_LM^T * W

    // Compact sliced Schur blocks for branchless hot-loop dot products
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> W_act_T_{};   // M x Kb
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_inv_sub_{}; // Kv x Kb
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> W_need_{};    // Kv x M

    // Cached LU factorization of the M x M nonlinear Jacobian for Quasi-Newton reuse
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> LU_cache_{};
    std::array<int, kMaxSolverNodes> perm_cache_{};
    std::array<double, kMaxSolverNodes> dv_nl_prev_{};
    double vcc_lu_cached_ = -1.0;
    bool lu_valid_ = false;
    bool has_dv_prev_ = false;

    std::array<double, 4> pots_cached_{-1.0, -1.0, -1.0, -1.0};
    bool lin_pots_dirty_ = true;

    // Working scratch arrays (zero heap allocations during audio run)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> A_work_{};
    std::array<double, kMaxSolverNodes> b_work_{};
    std::array<double, kMaxSolverNodes> v_sol_{};
    std::array<double, kMaxSolverNodes> v_next_{};

    // Smoothed controls
    double smooth_a_ = 0.004;
    double vcc_smooth_ = 9.0;
    std::array<double, 4> pots_smooth_{0.75, 0.5, 0.5, 0.5};

    // Output DC blocker (~7 Hz high-pass)
    double dc_x1_ = 0.0;
    double dc_y1_ = 0.0;
    double dc_r_ = 0.999;

    // Oversampling filters
    BiquadLPF up_lpf_;
    BiquadLPF down_lpf_;

    int last_iters_ = 0;
};

} // namespace breadboard
