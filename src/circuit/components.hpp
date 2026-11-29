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
    OpAmp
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

} // namespace breadboard
