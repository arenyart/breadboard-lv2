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
    int na, nc;
    DiodeParams p;
    double vcrit;
    double vd_prev;
};

struct NLBJT {
    int nc, nb, ne;
    BJTParams p;
    double vcrit_f;
    double vcrit_r;
    double vbe_prev;
    double vbc_prev;
};

struct NLOpAmp {
    int np, nm, no;
    OpAmpParams p;
    double vdiff_prev;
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
    int inNode() const { return in_node_; }
    int outNode() const { return out_node_; }
    int vccNode() const { return vcc_node_; }
    double nodeVoltage(int node) const {
        if (node <= 0 || node > num_nodes_) return 0.0;
        return v_sol_[static_cast<size_t>(node - 1)];
    }
    bool isLinearOnly() const {
        return diodes_.empty() && bjts_.empty() && opamps_.empty();
    }
    int lastIterations() const { return last_iters_; }

private:
    void rebuildStaticLinear(bool dc_mode);
    double stepSubsample(double vin_volts, double vcc_volts, const std::array<double, 4>& pots);
    bool solveLinearSystem(int n, double* A, double* b, double* x) const;

    inline void stampG(double* A, int n, int a, int b, double g) const {
        if (a > 0) A[(a - 1) * n + (a - 1)] += g;
        if (b > 0) A[(b - 1) * n + (b - 1)] += g;
        if (a > 0 && b > 0) {
            A[(a - 1) * n + (b - 1)] -= g;
            A[(b - 1) * n + (a - 1)] -= g;
        }
    }

    CircuitStatus status_ = CircuitStatus::OpenPath;
    int num_nodes_ = 0;
    int vcc_node_ = -1;
    int in_node_ = -1;
    int out_node_ = -1;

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
    std::vector<NLDiode> diodes_;
    std::vector<NLBJT> bjts_;
    std::vector<NLOpAmp> opamps_;

    // Precomputed static conductance matrix (flattened N*N)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_static_{};
    // Cached static + potentiometer conductance matrix (rebuilt only when pots move)
    std::array<double, kMaxSolverNodes * kMaxSolverNodes> G_lin_pots_{};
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
