#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

namespace breadboard {

enum class CompType : uint8_t {
    Wire = 0,
    Resistor,
    Capacitor,
    Inductor,
    Diode,
    BJT,
    Potentiometer,
    OpAmp,
    JFET,
    MOSFET,
    Vactrol,
    Jack
};

enum class PotTaper : uint8_t {
    Linear = 0,     // B taper
    AudioLog,       // A taper (standard volume/tone)
    ReverseLog      // C taper (classic Fuzz Face fuzz pot)
};

struct DiodeParams {
    const char* name;
    double Is;      // Saturation current (A)
    double n;       // Ideality factor
    double Rs;      // Series bulk resistance (Ohm)
    double Vf_nom;  // Nominal forward drop (for UI display)
};

struct BJTParams {
    const char* name;
    bool is_pnp;
    double Is;      // Transport saturation current (A)
    double Bf;      // Forward current gain (beta_F)
    double Br;      // Reverse current gain (beta_R)
    double nf;      // Forward emission coefficient
    double nr;      // Reverse emission coefficient
    double Va;      // Early voltage (V)
    double Icbo;    // Collector-base leakage (A, notable for Ge)
};

struct OpAmpParams {
    const char* name;
    double Aol;         // Open-loop DC gain
    double Rout;        // Output impedance (Ohm)
    double Rin;         // Input impedance (Ohm)
    double Vheadroom;   // Rail headroom loss from VCC and GND (V)
};

struct JFETParams {
    const char* name;
    double Vp;      // Pinch-off voltage (V, negative for N-channel)
    double Beta;    // Transconductance parameter (A/V^2); Idss = Beta * Vp^2
    double Lambda;  // Channel-length modulation (1/V)
    double Is_gate; // Gate-channel p-n junction saturation current (A)
};

struct MOSFETParams {
    const char* name;
    double Vth;     // Gate threshold voltage (V, positive for N-ch enhancement)
    double Kp;      // Transconductance parameter (A/V^2)
    double Lambda;  // Channel-length modulation (1/V)
    double Is_body; // Intrinsic S->D body diode saturation current (A)
};

struct VactrolParams {
    const char* name;
    bool is_lfo;        // true = 2-pin LFO-driven LDR, false = 4-pin LED + LDR optocoupler
    double R_dark;      // Dark cell resistance (Ohm)
    double R_on;        // Fully illuminated cell resistance (Ohm)
    double tau_atk;     // Optical attack time constant (s)
    double tau_rel;     // Optical CdS release/decay time constant (s)
    double I_led_ref;   // LED current (A) for ~50% illumination in 4-pin opto mode
    double gamma;       // Photoconductive nonlinearity exponent
};

// Standard thermal voltage at 300K
constexpr double kVt = 0.02585199;
constexpr double kGmin = 1e-9;

inline const DiodeParams& lookupDiode(const std::string& model) {
    static const DiodeParams kModels[] = {
        {"1N4148",  2.52e-9,  1.752, 0.568, 0.65},
        {"1N914",   2.52e-9,  1.752, 0.568, 0.65},
        {"1N34A",   2.60e-6,  1.600, 10.0,  0.30},
        {"LED_RED", 1.0e-17,  2.000, 5.0,   1.75},
        {"LED_GRN", 2.3e-18,  2.300, 6.0,   2.10},
        {"BAT41",   1.0e-5,   1.080, 3.0,   0.25},
        {"1N4001",  1.41e-8,  1.984, 0.034, 0.70},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default 1N4148
}

inline const BJTParams& lookupBJT(const std::string& model) {
    static const BJTParams kModels[] = {
        // name,     pnp,   Is,       Bf,    Br,  nf,    nr,    Va,    Icbo
        {"2N3904",  false, 6.73e-15, 220.0, 2.0, 1.00,  1.00,  75.0,  0.0},
        {"2N5088",  false, 5.91e-15, 450.0, 3.0, 1.00,  1.00,  80.0,  0.0},
        {"BC108",   false, 1.00e-14, 300.0, 3.0, 1.00,  1.00,  80.0,  0.0},
        {"2N2222",  false, 1.43e-14, 200.0, 2.5, 1.00,  1.00,  74.0,  0.0},
        {"AC128",   true,  1.50e-6,   95.0, 4.0, 1.45,  1.50,  40.0,  12e-6},
        {"2N3906",  true,  6.73e-15, 180.0, 2.0, 1.00,  1.00,  50.0,  0.0},
        {"MPSA18",  false, 5.00e-15, 650.0, 3.0, 1.00,  1.00,  80.0,  0.0},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default 2N3904
}

inline const OpAmpParams& lookupOpAmp(const std::string& model) {
    static const OpAmpParams kModels[] = {
        {"TL072",   50000.0, 75.0,  1e9,  1.1},
        {"LM308",   45000.0, 90.0,  4e7,  1.25},
        {"JRC4558", 40000.0, 80.0,  5e6,  1.2},
        {"LM741",   30000.0, 100.0, 2e6,  1.5},
        {"NE5532",  60000.0, 50.0,  3e5,  1.1},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default TL072
}

inline const JFETParams& lookupJFET(const std::string& model) {
    static const JFETParams kModels[] = {
        // name,     Vp,     Beta,     Lambda, Is_gate
        {"J201",    -0.85,  1.40e-3,  0.008,  1.0e-13},
        {"2N5457",  -1.60,  1.17e-3,  0.005,  1.0e-13},
        {"MPF102",  -2.40,  1.15e-3,  0.006,  1.0e-13},
        {"2N5485",  -2.00,  1.25e-3,  0.005,  1.0e-13},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default J201
}

inline const MOSFETParams& lookupMOSFET(const std::string& model) {
    static const MOSFETParams kModels[] = {
        // name,     Vth,   Kp,    Lambda, Is_body
        {"BS170",   1.90,  0.08,  0.020,  2.52e-9},
        {"2N7000",  2.05,  0.07,  0.020,  2.52e-9},
        {"IRF510",  3.00,  0.25,  0.015,  5.00e-9},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default BS170
}

inline const VactrolParams& lookupVactrol(const std::string& model) {
    static const VactrolParams kModels[] = {
        // name,        is_lfo, R_dark, R_on,   tau_atk, tau_rel, I_led_ref, gamma
        {"VTL5C1",      false,  500e3,  500.0,  0.0025,  0.045,   0.003,     1.4},
        {"VTL5C3",      false,  1.0e6,  1500.0, 0.0050,  0.120,   0.002,     1.3},
        {"OPTO_LFO",    true,   500e3,  1200.0, 0.0040,  0.035,   0.003,     1.5},
    };
    for (const auto& m : kModels) {
        if (model == m.name) return m;
    }
    return kModels[0]; // default VTL5C1
}

inline double evalPotTaper(double t, PotTaper taper) {
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    constexpr double kCurve = 3.2;
    static const double kDenom = std::exp(kCurve) - 1.0;
    switch (taper) {
        case PotTaper::Linear:
            return t;
        case PotTaper::AudioLog:
            return (std::exp(kCurve * t) - 1.0) / kDenom;
        case PotTaper::ReverseLog:
            return 1.0 - (std::exp(kCurve * (1.0 - t)) - 1.0) / kDenom;
    }
    return t;
}

// SPICE-style p-n junction voltage limiter to guarantee Newton-Raphson convergence
inline double pnjlim(double vnew, double vold, double nvt, double vcrit) {
    if (vnew > vcrit && std::fabs(vnew - vold) > 2.0 * nvt) {
        if (vold > 0.0) {
            double arg = 1.0 + (vnew - vold) / nvt;
            if (arg > 0.0) {
                vnew = vold + nvt * std::log(arg);
            } else {
                vnew = vcrit;
            }
        } else {
            double arg = vnew / nvt;
            vnew = (arg > 0.0) ? nvt * std::log(arg) : vcrit;
        }
    }
    // Clamp extreme reverse/forward swings to avoid numerical overflow
    if (vnew > 3.5) vnew = 3.5;
    if (vnew < -30.0) vnew = -30.0;
    return vnew;
}

// Scale-aware Newton-Raphson limiter for steep tanh(vdiff / vk) op-amp saturation.
// Prevents 2-cycle rail-to-rail ping-pong when crossing the narrow active region.
inline double opampLim(double vdiff, double vdiff_prev, double vk) {
    const double x = vdiff / vk;
    const double x_old = vdiff_prev / vk;

    // 1. Any sign flip overshooting past the knee -> damp cleanly inside the active region
    if (x * x_old < 0.0 && std::fabs(x) > 1.5) {
        return (x > 0.0 ? 0.5 : -0.5) * vk;
    }
    // 2. Exiting deep saturation toward the active region -> land gently on the knee
    if (std::fabs(x_old) > 3.5 && std::fabs(x) < 1.5) {
        return (x_old > 0.0 ? 1.5 : -1.5) * vk;
    }
    // 3. Leaving the active region -> step onto the knee first before jumping deep into a rail
    if (std::fabs(x_old) <= 2.4 && std::fabs(x) > 3.0) {
        return (x > 0.0 ? 2.6 : -2.6) * vk;
    }
    // 4. Large move within the same rail
    const double dv = vdiff - vdiff_prev;
    if (dv > 0.5) return vdiff_prev + 0.5;
    if (dv < -0.5) return vdiff_prev - 0.5;
    return vdiff;
}

// Fast inline IEEE-754 double-precision exp(x) for x in [-700, 700]
// Relative error < 6e-9 across the entire Shockley diode domain with zero libm calls.
inline double fastExp(double x) {
    if (x < -700.0) return 0.0;
    if (x > 700.0) x = 700.0;
    constexpr double kInvLn2 = 1.44269504088896340736;
    constexpr double kLn2Hi  = 0.69314718036912381649;
    constexpr double kLn2Lo  = 1.90821492927058770002e-10;

    // Positive-bias truncation avoids libm floor() on armhf while rounding to nearest int
    const int ki = static_cast<int>(x * kInvLn2 + 1024.5) - 1024;
    const double kd = static_cast<double>(ki);
    const double r = (x - kd * kLn2Hi) - kd * kLn2Lo;

    // Degree-7 Taylor polynomial via Estrin's scheme (|r| <= ln(2)/2 => rel err < 5.3e-9)
    const double r2 = r * r;
    const double r4 = r2 * r2;
    const double c01 = 1.0 + r;
    const double c23 = 0.5 + r * (1.0 / 6.0);
    const double c45 = (1.0 / 24.0) + r * (1.0 / 120.0);
    const double c67 = (1.0 / 720.0) + r * (1.0 / 5040.0);
    const double p = (c01 + r2 * c23) + r4 * (c45 + r2 * c67);

    const uint64_t bits = static_cast<uint64_t>(ki + 1023) << 52;
    double scale = 0.0;
    std::memcpy(&scale, &bits, sizeof(scale));
    return scale * p;
}

// Fast inline tanh(x) using fastExp (accurate to < 1e-8 across all x, zero libm calls)
inline double fastTanh(double x) {
    const double ax = std::fabs(x);
    if (ax >= 18.0) return (x < 0.0) ? -1.0 : 1.0;
    const double e2 = fastExp(-2.0 * ax);
    const double t = (1.0 - e2) / (1.0 + e2);
    return (x < 0.0) ? -t : t;
}

// Safe exponential diode evaluation with linear continuation above exp(kMaxExpArg)
// and exact fast-path for deeply reverse-biased junctions (exp(-22) < 3e-10).
inline void evalShockley(double vd, double Is, double inv_nvt, double& id, double& gd) {
    constexpr double kMaxExpArg = 42.0;
    constexpr double kMinExpArg = -22.0;
    const double arg = vd * inv_nvt;
    if (arg <= kMinExpArg) {
        id = -Is;
        gd = 0.0;
    } else if (arg <= kMaxExpArg) {
        const double ex = fastExp(arg);
        id = Is * (ex - 1.0);
        gd = (Is * inv_nvt) * ex;
    } else {
        static const double ex_max = std::exp(kMaxExpArg);
        const double gd_max = (Is * inv_nvt) * ex_max;
        const double id_max = Is * (ex_max - 1.0);
        id = id_max + gd_max * (vd - kMaxExpArg / inv_nvt);
        gd = gd_max;
    }
}

// Current-only Shockley evaluation for fast residual checks in cached-LU Chord-Newton
inline double evalShockleyI(double vd, double Is, double inv_nvt) {
    constexpr double kMaxExpArg = 42.0;
    constexpr double kMinExpArg = -22.0;
    const double arg = vd * inv_nvt;
    if (arg <= kMinExpArg) {
        return -Is;
    } else if (arg <= kMaxExpArg) {
        return Is * (fastExp(arg) - 1.0);
    } else {
        static const double ex_max = std::exp(kMaxExpArg);
        const double gd_max = (Is * inv_nvt) * ex_max;
        const double id_max = Is * (ex_max - 1.0);
        return id_max + gd_max * (vd - kMaxExpArg / inv_nvt);
    }
}

// C1-continuous Shichman-Hodges N-channel JFET channel model (forward & inverted vds)
// Returns drain-to-source current ich and exact partial derivatives (d/dvd, d/dvg, d/dvs).
inline void evalJFETChannel(double vgs, double vgd, double vds,
                            double beta, double vp, double lambda,
                            double& ich, double& g_d, double& g_g, double& g_s) {
    if (vds >= 0.0) {
        const double vov = vgs - vp;
        if (vov <= 0.0) {
            ich = g_d = g_g = g_s = 0.0;
            return;
        }
        const double lterm = 1.0 + lambda * vds;
        if (vds < vov) {
            const double poly = (2.0 * vov - vds) * vds;
            ich = beta * poly * lterm;
            const double gm  = 2.0 * beta * vds * lterm;
            const double gds = beta * (2.0 * (vov - vds) * lterm + lambda * poly);
            g_g = gm;
            g_d = gds;
            g_s = -(gm + gds);
        } else {
            const double vov2 = vov * vov;
            ich = beta * vov2 * lterm;
            const double gm  = 2.0 * beta * vov * lterm;
            const double gds = beta * lambda * vov2;
            g_g = gm;
            g_d = gds;
            g_s = -(gm + gds);
        }
    } else {
        const double vsd = -vds;
        const double vov = vgd - vp;
        if (vov <= 0.0) {
            ich = g_d = g_g = g_s = 0.0;
            return;
        }
        const double lterm = 1.0 + lambda * vsd;
        if (vsd < vov) {
            const double poly = (2.0 * vov - vsd) * vsd;
            ich = -beta * poly * lterm;
            const double gm  = 2.0 * beta * vsd * lterm;
            const double gsd = beta * (2.0 * (vov - vsd) * lterm + lambda * poly);
            g_g = -gm;
            g_s = -gsd;
            g_d = gm + gsd;
        } else {
            const double vov2 = vov * vov;
            ich = -beta * vov2 * lterm;
            const double gm  = 2.0 * beta * vov * lterm;
            const double gsd = beta * lambda * vov2;
            g_g = -gm;
            g_s = -gsd;
            g_d = gm + gsd;
        }
    }
}

// Smooth C-infinity softplus overdrive for enhancement MOSFET subthreshold knee
inline void evalMosSoftplus(double vg_ref, double vth, double& vov, double& dvov) {
    constexpr double kNsVt = 2.0 * kVt; // ~51.7 mV smooth subthreshold transition
    constexpr double kInvNsVt = 1.0 / kNsVt;
    const double u = (vg_ref - vth) * kInvNsVt;
    if (u <= -20.0) {
        vov = 0.0;
        dvov = 0.0;
    } else if (u >= 20.0) {
        vov = vg_ref - vth;
        dvov = 1.0;
    } else if (u >= 0.0) {
        const double emu = fastExp(-u);
        vov = (vg_ref - vth) + kNsVt * std::log(1.0 + emu);
        dvov = 1.0 / (1.0 + emu);
    } else {
        const double eu = fastExp(u);
        vov = kNsVt * std::log(1.0 + eu);
        dvov = eu / (1.0 + eu);
    }
}

// Smooth SPICE Level-1 N-channel enhancement MOSFET channel model (forward & inverted vds)
inline void evalMOSFETChannel(double vgs, double vgd, double vds,
                              double kp, double vth, double lambda,
                              double& ich, double& g_d, double& g_g, double& g_s) {
    const double half_kp = 0.5 * kp;
    if (vds >= 0.0) {
        double vov = 0.0, dvov = 0.0;
        evalMosSoftplus(vgs, vth, vov, dvov);
        if (vov <= 0.0) {
            ich = g_d = g_g = g_s = 0.0;
            return;
        }
        const double lterm = 1.0 + lambda * vds;
        if (vds < vov) {
            const double poly = (2.0 * vov - vds) * vds;
            ich = half_kp * poly * lterm;
            const double gm  = kp * vds * lterm * dvov;
            const double gds = half_kp * (2.0 * (vov - vds) * lterm + lambda * poly);
            g_g = gm;
            g_d = gds;
            g_s = -(gm + gds);
        } else {
            const double vov2 = vov * vov;
            ich = half_kp * vov2 * lterm;
            const double gm  = kp * vov * lterm * dvov;
            const double gds = half_kp * lambda * vov2;
            g_g = gm;
            g_d = gds;
            g_s = -(gm + gds);
        }
    } else {
        const double vsd = -vds;
        double vov = 0.0, dvov = 0.0;
        evalMosSoftplus(vgd, vth, vov, dvov);
        if (vov <= 0.0) {
            ich = g_d = g_g = g_s = 0.0;
            return;
        }
        const double lterm = 1.0 + lambda * vsd;
        if (vsd < vov) {
            const double poly = (2.0 * vov - vsd) * vsd;
            ich = -half_kp * poly * lterm;
            const double gm  = kp * vsd * lterm * dvov;
            const double gsd = half_kp * (2.0 * (vov - vsd) * lterm + lambda * poly);
            g_g = -gm;
            g_s = -gsd;
            g_d = gm + gsd;
        } else {
            const double vov2 = vov * vov;
            ich = -half_kp * vov2 * lterm;
            const double gm  = kp * vov * lterm * dvov;
            const double gsd = half_kp * lambda * vov2;
            g_g = -gm;
            g_s = -gsd;
            g_d = gm + gsd;
        }
    }
}

} // namespace breadboard
