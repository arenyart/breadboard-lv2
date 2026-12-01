#include "../src/circuit/mna_solver.hpp"
#include "../src/circuit/netlist.hpp"
#include "../src/circuit/presets.hpp"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace breadboard;

static int g_failures = 0;

#define CHECK(cond, msg, ...) do { \
    if (!(cond)) { \
        std::fprintf(stderr, "FAIL [%s:%d]: " msg "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
        ++g_failures; \
    } \
} while (0)

struct SignalMetrics {
    double rms = 0.0;
    double peak_pos = 0.0;
    double peak_neg = 0.0;
    double fund_amp = 0.0;
    double thd_pct = 0.0;
    double dc_offset = 0.0;
    double cpu_ms_per_sec = 0.0;
};

static SignalMetrics measureSine(MNASolver& solver,
                                 double freq_hz,
                                 double vin_peak,
                                 double vcc,
                                 const std::array<double, 4>& pots,
                                 double sample_rate = 48000.0) {
    // Warm up 150ms to let coupling caps settle
    const int warmup = static_cast<int>(0.15 * sample_rate);
    const int n_eval = static_cast<int>(0.10 * sample_rate); // 100ms exact integer cycles for 100Hz/440Hz/1000Hz
    const double two_pi = 6.28318530717958647692;

    for (int i = 0; i < warmup; ++i) {
        double t = static_cast<double>(i) / sample_rate;
        solver.processSample(vin_peak * std::sin(two_pi * freq_hz * t), vcc, pots);
    }

    std::vector<double> buf(static_cast<size_t>(n_eval));
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < n_eval; ++i) {
        double t = static_cast<double>(warmup + i) / sample_rate;
        buf[static_cast<size_t>(i)] = solver.processSample(vin_peak * std::sin(two_pi * freq_hz * t), vcc, pots);
    }
    auto t1 = std::chrono::steady_clock::now();
    double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    SignalMetrics m;
    m.cpu_ms_per_sec = elapsed_ms * (sample_rate / static_cast<double>(n_eval));

    double sum = 0.0, sum_sq = 0.0;
    for (double y : buf) {
        sum += y;
        sum_sq += y * y;
        if (y > m.peak_pos) m.peak_pos = y;
        if (y < m.peak_neg) m.peak_neg = y;
    }
    m.dc_offset = sum / static_cast<double>(n_eval);
    m.rms = std::sqrt(sum_sq / static_cast<double>(n_eval));

    // DFT at fundamental and harmonics 2..7
    double harm_sq = 0.0;
    for (int h = 1; h <= 7; ++h) {
        double re = 0.0, im = 0.0;
        double w = two_pi * freq_hz * h / sample_rate;
        for (int i = 0; i < n_eval; ++i) {
            double ph = w * static_cast<double>(warmup + i);
            re += buf[static_cast<size_t>(i)] * std::cos(ph);
            im += buf[static_cast<size_t>(i)] * std::sin(ph);
        }
        double amp = 2.0 * std::sqrt(re * re + im * im) / static_cast<double>(n_eval);
        if (h == 1) m.fund_amp = amp;
        else harm_sq += amp * amp;
    }
    m.thd_pct = (m.fund_amp > 1e-6) ? (100.0 * std::sqrt(harm_sq) / m.fund_amp) : 0.0;
    return m;
}

static void testBasicPhysics() {
    std::printf("=== Test 1: Basic Electrical Physics ===\n");

    // 1a. Resistive voltage divider: IN (with 2.2k source) -> 10k -> OUT -> 10k -> GND
    // Expected transfer: 10k / (2.2k + 10k + 10k) = 10 / 22.2 = 0.45045
    {
        auto net = compileBreadboardNetlist("W:W1:IN,A1:red;R:R1:B1,B5:10k;R:R2:C5,GN5:10k;W:W2:D5,OUT:green");
        CHECK(net.status == CircuitStatus::Ok, "Divider status should be Ok");
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.5, 0.5, 0.5, 0.5});
        auto m = measureSine(s, 400.0, 1.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        double expected = 10.0 / 22.2;
        std::printf("  Voltage divider gain: %.4f (expected %.4f), THD: %.3f%%\n", m.fund_amp, expected, m.thd_pct);
        CHECK(std::fabs(m.fund_amp - expected) < 0.01, "Divider gain mismatch");
        CHECK(m.thd_pct < 0.1, "Divider should be linear");
    }

    // 1b. RC Low-Pass Filter: R=10k (+ 2.2k src = 12.2k), C=10nF -> fc = 1 / (2*pi*12.2k*10n) = 1304.5 Hz
    {
        auto net = compileBreadboardNetlist("W:W1:IN,A1:red;R:R1:B1,B5:10k;C:C1:C5,GN5:10n;W:W2:D5,OUT:green");
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.5, 0.5, 0.5, 0.5});
        auto m_lo = measureSine(s, 100.0, 1.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        auto m_fc = measureSine(s, 1300.0, 1.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        auto m_hi = measureSine(s, 6000.0, 1.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        std::printf("  RC LPF (fc=1305Hz): 100Hz=%.3f, 1300Hz=%.3f (expect ~0.707), 6kHz=%.3f\n",
                    m_lo.fund_amp, m_fc.fund_amp, m_hi.fund_amp);
        CHECK(m_lo.fund_amp > 0.95, "RC LPF passband should be ~1");
        CHECK(std::fabs(m_fc.fund_amp - 0.707) < 0.03, "RC LPF -3dB point mismatch");
        CHECK(m_hi.fund_amp < 0.25, "RC LPF stopband should attenuate");
    }

    // 1c. Diode Clipping comparison: 1N34A (Ge ~0.3V) < 1N4148 (Si ~0.65V) < LED_RED (~1.75V)
    {
        auto runClipper = [](const char* diode) {
            std::string dsl = std::string("W:W1:IN,A1:red;R:R1:B1,B5:1k;D:D1:C5,GN5:") + diode +
                              ";D:D2:GN6,C6:" + diode + ";W:W3:D5,D6:blue;W:W2:E5,OUT:green";
            auto net = compileBreadboardNetlist(dsl);
            MNASolver s;
            s.compile(net, 48000.0, 2, 9.0, {0.5, 0.5, 0.5, 0.5});
            return measureSine(s, 400.0, 4.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        };
        auto m_ge  = runClipper("1N34A");
        auto m_si  = runClipper("1N4148");
        auto m_led = runClipper("LED_RED");
        std::printf("  Diode clip peaks (4V in): Ge(1N34A)=%.3fV, Si(1N4148)=%.3fV, RedLED=%.3fV\n",
                    m_ge.peak_pos, m_si.peak_pos, m_led.peak_pos);
        CHECK(m_ge.peak_pos > 0.20 && m_ge.peak_pos < 0.45, "Ge diode clip voltage out of range");
        CHECK(m_si.peak_pos > 0.55 && m_si.peak_pos < 0.85, "Si diode clip voltage out of range");
        CHECK(m_led.peak_pos > 1.50 && m_led.peak_pos < 2.00, "Red LED clip voltage out of range");
        CHECK(m_ge.peak_pos < m_si.peak_pos && m_si.peak_pos < m_led.peak_pos, "Diode threshold ordering wrong");
    }

    // 1d. Safety checks: shorted rail & open circuit detection
    {
        auto shorted = compileBreadboardNetlist("W:W1:VP1,GN1:red");
        CHECK(shorted.status == CircuitStatus::ShortedRail, "Rail short must be detected");
        auto open = compileBreadboardNetlist("W:W1:IN,A1:red;R:R1:B1,B5:10k");
        CHECK(open.status == CircuitStatus::OpenPath, "Open path must be detected");
        std::printf("  Safety checks: ShortedRail & OpenPath detected OK\n");
    }

    // 1e. On-board Audio Jack components (X:ID:Tip,Sleeve:IN|OUT)
    {
        // Place IN and OUT jacks directly in the middle of the breadboard (cols 5 & 12)
        auto net = compileBreadboardNetlist(
            "X:IN1:A5,GN5:IN;R:R1:B5,B12:10k;R:R2:C12,GN12:10k;X:OUT1:A12,GN12:OUT");
        CHECK(net.status == CircuitStatus::Ok, "On-board jack divider failed: %s", net.error_msg.c_str());
        MNASolver s;
        CHECK(s.compile(net, 48000.0, 2, 9.0, {0.5, 0.5, 0.5, 0.5}), "On-board jack solver init failed");
        auto m = measureSine(s, 400.0, 1.0, 9.0, {0.5, 0.5, 0.5, 0.5});
        double expected = 10.0 / 22.2;
        CHECK(std::fabs(m.fund_amp - expected) < 0.01,
              "On-board jack divider gain mismatch: got %.4f, expected %.4f", m.fund_amp, expected);

        // Tip & Sleeve shorted on the same vertical strip -> Input shorted to GND (OpenPath)
        auto tip_short = compileBreadboardNetlist("X:IN1:A5,B5:IN;W:W1:C5,C10:blue;X:OUT1:A10,GN10:OUT");
        CHECK(tip_short.status == CircuitStatus::OpenPath, "Tip-to-Sleeve short must report OpenPath");

        // Sleeve plugged into +9V rail -> ShortedRail
        auto slv_vcc = compileBreadboardNetlist("X:IN1:A5,VP5:IN;W:W1:C5,C10:blue;X:OUT1:A10,GN10:OUT");
        CHECK(slv_vcc.status == CircuitStatus::ShortedRail, "Jack sleeve on +9V must report ShortedRail");

        // Missing OUT jack -> OpenPath
        auto no_out = compileBreadboardNetlist("X:IN1:A5,GN5:IN;R:R1:B5,B10:10k");
        CHECK(no_out.status == CircuitStatus::OpenPath, "Missing OUT jack must report OpenPath");

        std::printf("  On-board Jacks (X): mid-board divider gain=%.4f (expect %.4f), Tip-Gnd/Slv-VCC/Missing checks OK\n",
                    m.fund_amp, expected);
    }
}

static void testAllPresets() {
    std::printf("\n=== Test 2: All %zu Guitar Pedal Breadboard Presets ===\n", kNumPresets);
    const auto* presets = getPresets();
    for (size_t i = 0; i < kNumPresets; ++i) {
        const auto& p = presets[i];
        auto net = compileBreadboardNetlist(p.netlist);
        CHECK(net.status == CircuitStatus::Ok, "Preset %zu (%s) compile failed: %s",
              i, p.short_name, net.error_msg.c_str());

        std::array<double, 4> pots = {p.default_pots[0], p.default_pots[1], p.default_pots[2], p.default_pots[3]};
        MNASolver s;
        bool ok = s.compile(net, 48000.0, 2, 9.0, pots);
        CHECK(ok, "Preset %zu (%s) solver init failed", i, p.short_name);

        // Realistic electric guitar pickup signal: 0.25V peak at 200Hz (or 600Hz for Wah/Treble Boost)
        double test_hz = (i == 8 || i == 10) ? 800.0 : 200.0;
        auto m = measureSine(s, test_hz, 0.25, 9.0, pots);
        std::printf("  [%2zu] %-15s | nodes=%2d | rms=%.3fV | peak=[%+.3f,%+.3f]V | THD=%5.1f%% | CPU=%.1f ms/s (%.1f%% RT)\n",
                    i, p.short_name, s.numNodes(), m.rms, m.peak_neg, m.peak_pos, m.thd_pct,
                    m.cpu_ms_per_sec, m.cpu_ms_per_sec / 10.0);

        CHECK(std::isfinite(m.rms) && m.rms > 0.02, "Preset %zu (%s) output too weak (rms=%.5f)", i, p.short_name, m.rms);
        CHECK(std::fabs(m.dc_offset) < 0.05, "Preset %zu (%s) excessive DC offset (%.4f)", i, p.short_name, m.dc_offset);

        // Verify fuzz/distortion/octave/overdrive pedals actually produce rich harmonics!
        if (i <= 3 || i == 5 || i == 6 || i == 7 || i == 9 || i == 12 || i == 13 || i == 16 || i == 17) {
            CHECK(m.thd_pct > 10.0, "Preset %zu (%s) expected distortion/fuzz THD > 10%%, got %.2f%%",
                  i, p.short_name, m.thd_pct);
        }
        // Verify Blank Board is clean linear bypass
        if (i == 18) {
            CHECK(m.thd_pct < 0.1, "Blank bypass should be clean linear");
        }
    }

    // Verify potentiometer sweeps actually change gain/tone!
    std::printf("\n=== Test 3: Signature Circuit Physics Verification ===\n");
    {
        auto net = compileBreadboardNetlist(presets[1].netlist); // Silicon Fuzz Face
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.0, 0.6, 0.5, 0.5});
        auto m_low  = measureSine(s, 200.0, 0.02, 9.0, {0.0, 0.6, 0.5, 0.5});
        auto m_high = measureSine(s, 200.0, 0.02, 9.0, {0.95, 0.6, 0.5, 0.5});
        auto m_sag  = measureSine(s, 200.0, 0.15, 4.5, {0.95, 0.6, 0.5, 0.5});
        auto m_9v   = measureSine(s, 200.0, 0.15, 9.0, {0.95, 0.6, 0.5, 0.5});
        std::printf("  Si Fuzz Face (20mV in) Fuzz=0.00: rms=%.3fV THD=%.1f%% | Fuzz=0.95: rms=%.3fV THD=%.1f%%\n",
                    m_low.rms, m_low.thd_pct, m_high.rms, m_high.thd_pct);
        std::printf("  Si Fuzz Face (150mV)   Vcc=9.0V:  rms=%.3fV THD=%.1f%% | Vcc=4.5V:  rms=%.3fV THD=%.1f%%\n",
                    m_9v.rms, m_9v.thd_pct, m_sag.rms, m_sag.thd_pct);
        CHECK(m_high.rms > m_low.rms * 1.2 && m_high.thd_pct > m_low.thd_pct * 1.8,
              "Fuzz pot should dramatically increase distortion/sustain");
        CHECK(std::fabs(m_sag.rms - m_9v.rms) > 0.05, "Battery sag (4.5V) should audibly alter circuit");
    }

    // Verify ProCo RAT Distortion sweep & classic Filter treble cut (CW = darker)
    {
        auto net = compileBreadboardNetlist(presets[6].netlist); // ProCo RAT
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.05, 0.8, 0.1, 0.5});
        auto m_clean = measureSine(s, 200.0, 0.08, 9.0, {0.05, 0.8, 0.1, 0.5});
        auto m_dist  = measureSine(s, 200.0, 0.08, 9.0, {0.90, 0.8, 0.1, 0.5});
        auto m_brt   = measureSine(s, 3000.0, 0.05, 9.0, {0.40, 0.8, 0.05, 0.5});
        auto m_drk   = measureSine(s, 3000.0, 0.05, 9.0, {0.40, 0.8, 0.95, 0.5});
        std::printf("  ProCo RAT Dist=0.05: rms=%.3fV THD=%.1f%% | Dist=0.90: rms=%.3fV THD=%.1f%%\n",
                    m_clean.rms, m_clean.thd_pct, m_dist.rms, m_dist.thd_pct);
        std::printf("  ProCo RAT Filter (3kHz): CCW(bright)=%.3fV | CW(dark)=%.3fV\n",
                    m_brt.rms, m_drk.rms);
        CHECK(m_dist.thd_pct > m_clean.thd_pct + 20.0, "RAT Distortion pot should strongly increase hard-clip THD");
        CHECK(m_brt.rms > m_drk.rms * 2.5, "RAT Filter pot (CW) should strongly attenuate 3kHz treble");

        // Regression: verify zero rail-saturation NR ping-pong glitches on guitar transients
        int rat_glitches = 0, rat_nonconv = 0;
        for (int os : {1, 2}) {
            for (double dist : {0.35, 0.75, 0.95}) {
                std::array<double, 4> rp = {dist, 0.70, 0.35, 0.50};
                MNASolver sr;
                sr.compile(net, 48000.0, os, 9.0, rp);
                double p1 = 0.0, p2 = 0.0;
                for (int i = 0; i < 4800; ++i) {
                    double t = i / 48000.0;
                    double env = std::exp(-t * 4.0);
                    double x = 0.25 * env * (std::sin(2.0 * M_PI * 110.0 * t) + 0.5 * std::sin(2.0 * M_PI * 220.0 * t));
                    double y = sr.processSample(x, 9.0, rp);
                    if (sr.lastIterations() >= 20) ++rat_nonconv;
                    if (i > 100) {
                        double d1 = p1 - p2, d2 = y - p1;
                        if (d1 * d2 < 0.0 && std::fabs(d1) > 0.05 && std::fabs(d2) > 0.05) ++rat_glitches;
                    }
                    p2 = p1; p1 = y;
                }
            }
        }
        std::printf("  ProCo RAT transient stability (1x/2x OS): glitches=%d, nonconv=%d\n", rat_glitches, rat_nonconv);
        CHECK(rat_glitches == 0 && rat_nonconv == 0, "RAT must have zero op-amp rail-saturation glitches");
    }

    // Verify Big Muff Tone Stack tilt (Bass vs Treble)
    {
        auto net = compileBreadboardNetlist(presets[7].netlist); // Big Muff Pi
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.8, 0.7, 0.05, 0.5});
        auto m_bass_lo = measureSine(s, 120.0, 0.15, 9.0, {0.8, 0.7, 0.05, 0.5});
        auto m_bass_hi = measureSine(s, 120.0, 0.15, 9.0, {0.8, 0.7, 0.95, 0.5});
        auto m_treb_lo = measureSine(s, 2500.0, 0.15, 9.0, {0.8, 0.7, 0.05, 0.5});
        auto m_treb_hi = measureSine(s, 2500.0, 0.15, 9.0, {0.8, 0.7, 0.95, 0.5});
        std::printf("  Big Muff Tone (120Hz): dark=%.3fV bright=%.3fV | (2.5kHz): dark=%.3fV bright=%.3fV\n",
                    m_bass_lo.rms, m_bass_hi.rms, m_treb_lo.rms, m_treb_hi.rms);
        CHECK(m_bass_lo.rms > m_bass_hi.rms * 1.4, "Big Muff Tone CCW should emphasize bass");
        CHECK(m_treb_hi.rms > m_treb_lo.rms * 1.8, "Big Muff Tone CW should emphasize treble");
    }

    // Verify Crybaby Inductor Wah resonant frequency sweep (Heel -> Toe)
    {
        auto net = compileBreadboardNetlist(presets[8].netlist); // Crybaby Wah
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.1, 0.8, 0.8, 0.5});
        auto m_heel_lo = measureSine(s, 450.0, 0.04, 9.0, {0.05, 0.8, 0.8, 0.5});
        auto m_heel_hi = measureSine(s, 1600.0, 0.04, 9.0, {0.05, 0.8, 0.8, 0.5});
        auto m_toe_lo  = measureSine(s, 450.0, 0.04, 9.0, {0.95, 0.8, 0.8, 0.5});
        auto m_toe_hi  = measureSine(s, 1600.0, 0.04, 9.0, {0.95, 0.8, 0.8, 0.5});
        std::printf("  Crybaby Wah Heel: 450Hz=%.3fV 1.6kHz=%.3fV | Toe: 450Hz=%.3fV 1.6kHz=%.3fV\n",
                    m_heel_lo.rms, m_heel_hi.rms, m_toe_lo.rms, m_toe_hi.rms);
        CHECK(m_heel_lo.rms > m_heel_hi.rms * 1.3, "Wah heel-down should peak lower than 1.6kHz");
        CHECK(m_toe_hi.rms > m_toe_lo.rms * 1.3, "Wah toe-down should peak higher than 450Hz");
    }

    // Verify Green Ringer Octave-Up: 2nd harmonic (400Hz) dominates 1st harmonic (200Hz) at full Octave Mix!
    {
        auto net = compileBreadboardNetlist(presets[9].netlist); // Green Ringer
        MNASolver s;
        std::array<double, 4> pots = {0.85, 0.8, 1.0, 0.5};
        s.compile(net, 48000.0, 2, 9.0, pots);
        const int warmup = 7200, n_eval = 4800;
        const double two_pi = 6.28318530717958647692;
        for (int i = 0; i < warmup; ++i)
            s.processSample(0.20 * std::sin(two_pi * 200.0 * i / 48000.0), 9.0, pots);
        double re1 = 0, im1 = 0, re2 = 0, im2 = 0;
        for (int i = 0; i < n_eval; ++i) {
            double y = s.processSample(0.20 * std::sin(two_pi * 200.0 * (warmup + i) / 48000.0), 9.0, pots);
            double ph1 = two_pi * 200.0 * (warmup + i) / 48000.0;
            double ph2 = two_pi * 400.0 * (warmup + i) / 48000.0;
            re1 += y * std::cos(ph1); im1 += y * std::sin(ph1);
            re2 += y * std::cos(ph2); im2 += y * std::sin(ph2);
        }
        double a1 = 2.0 * std::hypot(re1, im1) / n_eval;
        double a2 = 2.0 * std::hypot(re2, im2) / n_eval;
        std::printf("  Green Ringer Octave-Up (200Hz in): f1(200Hz)=%.3fV, f2(400Hz octave)=%.3fV (ratio=%.2fx)\n",
                    a1, a2, (a1 > 1e-6) ? (a2 / a1) : 99.0);
        CHECK(a2 > a1 * 1.5, "Green Ringer 2nd harmonic (octave up) should strongly exceed fundamental");
    }

    // Verify Dallas Rangemaster Treble Boost frequency tilt & Range knob
    {
        auto net = compileBreadboardNetlist(presets[10].netlist); // Rangemaster
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.8, 0.5, 0.0, 0.5});
        auto m_100_tb = measureSine(s, 100.0, 0.05, 9.0, {0.8, 0.5, 0.0, 0.5});
        auto m_2k_tb  = measureSine(s, 2000.0, 0.05, 9.0, {0.8, 0.5, 0.0, 0.5});
        auto m_100_fr = measureSine(s, 100.0, 0.05, 9.0, {0.8, 0.5, 1.0, 0.5});
        std::printf("  Rangemaster TrebleMode: 100Hz=%.3fV 2kHz=%.3fV | FullRange 100Hz=%.3fV\n",
                    m_100_tb.rms, m_2k_tb.rms, m_100_fr.rms);
        CHECK(m_2k_tb.rms > m_100_tb.rms * 2.0, "Rangemaster Treble mode should strongly boost highs over 100Hz");
        CHECK(m_100_fr.rms > m_100_tb.rms * 1.5, "Rangemaster Range CW should restore low-end bass");
    }

    // Verify 3-Band Amp Tone Stack Bass / Mid / Treble controls
    {
        auto net = compileBreadboardNetlist(presets[11].netlist); // Amp Tone TMB
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.5, 0.5, 0.5, 0.8});
        auto b_cut = measureSine(s, 100.0, 0.08, 9.0, {0.0, 0.5, 0.5, 0.8});
        auto b_bst = measureSine(s, 100.0, 0.08, 9.0, {1.0, 0.5, 0.5, 0.8});
        auto m_cut = measureSine(s, 550.0, 0.08, 9.0, {0.5, 0.0, 0.5, 0.8});
        auto m_bst = measureSine(s, 550.0, 0.08, 9.0, {0.5, 1.0, 0.5, 0.8});
        auto t_cut = measureSine(s, 4000.0, 0.08, 9.0, {0.5, 0.5, 0.0, 0.8});
        auto t_bst = measureSine(s, 4000.0, 0.08, 9.0, {0.5, 0.5, 1.0, 0.8});
        std::printf("  Amp Tone TMB: Bass[%.3f->%.3f] Mid[%.3f->%.3f] Treb[%.3f->%.3f]\n",
                    b_cut.rms, b_bst.rms, m_cut.rms, m_bst.rms, t_cut.rms, t_bst.rms);
        CHECK(b_bst.rms > b_cut.rms * 1.4, "TMB Bass pot should boost 100Hz");
        CHECK(m_bst.rms > m_cut.rms * 1.3, "TMB Mid pot should boost 550Hz");
        CHECK(t_bst.rms > t_cut.rms * 2.0, "TMB Treble pot should boost 4kHz");
    }

    // Verify Electra asymmetric clipping (positive vs negative peaks differ because of Si vs Ge diodes!)
    {
        auto net = compileBreadboardNetlist(presets[3].netlist); // Electra Distortion
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.9, 0.8, 0.9, 0.5});
        auto m = measureSine(s, 200.0, 0.30, 9.0, {0.9, 0.8, 0.9, 0.5});
        double asym = std::fabs(m.peak_pos - std::fabs(m.peak_neg));
        std::printf("  Electra asymmetric clip: +peak=%.3fV, -peak=-%.3fV (diff=%.3fV)\n",
                    m.peak_pos, std::fabs(m.peak_neg), asym);
        CHECK(asym > 0.03, "Electra Si+Ge diodes should produce asymmetric waveform");
    }

    // Verify JFET Valve Overdrive (J201 + 2N5457) Drive & Tone controls
    {
        auto net = compileBreadboardNetlist(presets[12].netlist); // JFET Valve OD
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.15, 0.7, 0.7, 0.5});
        auto m_lo = measureSine(s, 200.0, 0.12, 9.0, {0.15, 0.7, 0.7, 0.5});
        auto m_hi = measureSine(s, 200.0, 0.12, 9.0, {0.95, 0.7, 0.7, 0.5});
        auto m_dk = measureSine(s, 3000.0, 0.05, 9.0, {0.40, 0.7, 0.05, 0.5});
        auto m_br = measureSine(s, 3000.0, 0.05, 9.0, {0.40, 0.7, 0.95, 0.5});
        std::printf("  JFET Valve OD Drive=0.15: rms=%.3fV THD=%.1f%% | Drive=0.95: rms=%.3fV THD=%.1f%% | Tone3k[%.3f->%.3f]\n",
                    m_lo.rms, m_lo.thd_pct, m_hi.rms, m_hi.thd_pct, m_dk.rms, m_br.rms);
        CHECK(m_hi.thd_pct > m_lo.thd_pct + 12.0, "JFET Valve OD Drive should increase tube-like overdrive THD");
        CHECK(m_br.rms > m_dk.rms * 1.5, "JFET Valve OD Tone should sweep 3kHz treble");
    }

    // Verify MOSFET Boost / OD (BS170 SHO-style Crackle gain + diode-wired BS170 asymmetric Bite)
    {
        auto net = compileBreadboardNetlist(presets[13].netlist); // MOSFET Boost
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.05, 0.7, 0.05, 0.5});
        auto m_cln  = measureSine(s, 200.0, 0.08, 9.0, {0.05, 0.7, 0.05, 0.5});
        auto m_bst  = measureSine(s, 200.0, 0.08, 9.0, {0.95, 0.7, 0.05, 0.5});
        auto m_bite = measureSine(s, 200.0, 0.20, 9.0, {0.85, 0.8, 0.95, 0.5});
        double asym = std::fabs(m_bite.peak_pos - std::fabs(m_bite.peak_neg));
        std::printf("  MOSFET Boost Crackle[0.05->0.95]: rms %.3fV->%.3fV | Bite asym +%.3fV/-%.3fV (diff=%.3fV, THD=%.1f%%)\n",
                    m_cln.rms, m_bst.rms, m_bite.peak_pos, std::fabs(m_bite.peak_neg), asym, m_bite.thd_pct);
        CHECK(m_bst.rms > m_cln.rms * 2.5, "MOSFET Crackle pot should strongly boost signal");
        CHECK(m_bite.thd_pct > 15.0 && asym > 0.05, "Diode-wired BS170 Bite should add asymmetric MOSFET clipping");
    }

    // Verify Optical Tremolo LFO modulation depth (Vactrol OPTO_LFO)
    {
        auto net = compileBreadboardNetlist(presets[14].netlist); // Opto Tremolo
        MNASolver s;
        // Rate=0.70 (~4.6 Hz, period ~216ms), Depth=0.95
        std::array<double, 4> pots = {0.70, 0.80, 0.95, 0.50};
        s.compile(net, 48000.0, 2, 9.0, pots);
        const double two_pi = 6.28318530717958647692;
        // Warm up 100ms
        for (int i = 0; i < 4800; ++i)
            s.processSample(0.20 * std::sin(two_pi * 400.0 * i / 48000.0), 9.0, pots);
        // Measure short 10ms window RMS across 300ms (> 1 full LFO cycle)
        double min_rms = 1e9, max_rms = 0.0;
        for (int w = 0; w < 30; ++w) {
            double sq = 0.0;
            for (int k = 0; k < 480; ++k) {
                int idx = 4800 + w * 480 + k;
                double y = s.processSample(0.20 * std::sin(two_pi * 400.0 * idx / 48000.0), 9.0, pots);
                sq += y * y;
            }
            double wrms = std::sqrt(sq / 480.0);
            if (wrms < min_rms) min_rms = wrms;
            if (wrms > max_rms) max_rms = wrms;
        }
        std::printf("  Opto Tremolo (Depth=0.95): window RMS min=%.3fV max=%.3fV (ratio=%.2fx)\n",
                    min_rms, max_rms, (min_rms > 1e-6) ? (max_rms / min_rms) : 99.0);
        CHECK(max_rms > min_rms * 2.5, "Optical tremolo should produce deep smooth amplitude modulation");
    }

    // Verify Optical Feedback Compressor (4-pin VTL5C1 LED -> LDR gain reduction)
    {
        auto net = compileBreadboardNetlist(presets[15].netlist); // Opto Comp
        MNASolver s;
        std::array<double, 4> pots_comp = {0.95, 0.80, 0.50, 0.50};
        std::array<double, 4> pots_off  = {0.00, 0.80, 0.50, 0.50};
        s.compile(net, 48000.0, 2, 9.0, pots_comp);
        auto m_quiet = measureSine(s, 200.0, 0.04, 9.0, pots_comp);
        auto m_loud  = measureSine(s, 200.0, 0.40, 9.0, pots_comp);
        auto m_uncomp = measureSine(s, 200.0, 0.40, 9.0, pots_off);
        double gain_quiet = m_quiet.rms / (0.04 * 0.70710678);
        double gain_loud  = m_loud.rms  / (0.40 * 0.70710678);
        double gr_db = 20.0 * std::log10(gain_quiet / std::max(gain_loud, 1e-6));
        std::printf("  Opto Comp (VTL5C1): quietGain=%.2fx loudGain=%.2fx (GR=%.1f dB) | Comp=0 loudRMS=%.3fV vs Comp=0.95 %.3fV\n",
                    gain_quiet, gain_loud, gr_db, m_uncomp.rms, m_loud.rms);
        CHECK(gr_db > 4.0, "Optical compressor should produce >4dB gain reduction on loud signals");
        CHECK(m_uncomp.rms > m_loud.rms * 1.4, "Turning Comp knob to 0 should release optical gain reduction");
    }

    // Verify Klon Centaur: Clean Boost at Gain=0, 1N34A Ge overdrive at Gain=0.95, Active Treble cut/boost
    {
        auto net = compileBreadboardNetlist(presets[16].netlist); // Klon Centaur
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.0, 0.8, 0.5, 0.5});
        auto m_cln = measureSine(s, 300.0, 0.10, 9.0, {0.0, 0.8, 0.5, 0.5});
        auto m_od  = measureSine(s, 300.0, 0.10, 9.0, {0.95, 0.8, 0.5, 0.5});
        auto m_dk  = measureSine(s, 3000.0, 0.05, 9.0, {0.2, 0.8, 0.05, 0.5});
        auto m_br  = measureSine(s, 3000.0, 0.05, 9.0, {0.2, 0.8, 0.95, 0.5});
        std::printf("  Klon Centaur Gain=0.00: rms=%.3fV THD=%.1f%% | Gain=0.95: rms=%.3fV THD=%.1f%% | ActiveTreble3k[%.3f->%.3f]\n",
                    m_cln.rms, m_cln.thd_pct, m_od.rms, m_od.thd_pct, m_dk.rms, m_br.rms);
        CHECK(m_cln.rms > 0.05 && m_cln.thd_pct < 3.0, "Klon Gain=0 should pass clean boost path");
        CHECK(m_od.thd_pct > 20.0, "Klon Gain=0.95 should drive 1N34A Ge overdrive clipping");
        CHECK(m_br.rms > m_dk.rms * 2.0, "Klon Active Treble should strongly sweep 3kHz");
    }

    // Verify Marshall Bluesbreaker: high-headroom 4-diode soft clipping & Tone sweep
    {
        auto net = compileBreadboardNetlist(presets[17].netlist); // Bluesbreaker
        MNASolver s;
        s.compile(net, 48000.0, 2, 9.0, {0.05, 0.75, 0.6, 0.5});
        auto m_lo = measureSine(s, 250.0, 0.05, 9.0, {0.05, 0.75, 0.6, 0.5});
        auto m_hi = measureSine(s, 250.0, 0.20, 9.0, {0.95, 0.75, 0.6, 0.5});
        auto m_dk = measureSine(s, 3000.0, 0.04, 9.0, {0.25, 0.75, 0.05, 0.5});
        auto m_br = measureSine(s, 3000.0, 0.04, 9.0, {0.25, 0.75, 0.95, 0.5});
        std::printf("  Bluesbreaker LoGain: rms=%.3fV THD=%.1f%% | HiGain: rms=%.3fV THD=%.1f%% | Tone3k[%.3f->%.3f]\n",
                    m_lo.rms, m_lo.thd_pct, m_hi.rms, m_hi.thd_pct, m_dk.rms, m_br.rms);
        CHECK(m_lo.thd_pct < 3.0, "Bluesbreaker low gain / light pick should stay sparkling clean");
        CHECK(m_hi.thd_pct > 15.0, "Bluesbreaker high gain should engage 4-diode soft clipping");
        CHECK(m_br.rms > m_dk.rms * 1.8, "Bluesbreaker Tone should sweep 3kHz treble");
    }
}

int main() {
    testBasicPhysics();
    testAllPresets();
    if (g_failures == 0) {
        std::printf("\nALL CIRCUIT PHYSICS & PEDAL PRESET TESTS PASSED!\n");
        return 0;
    }
    std::fprintf(stderr, "\nFAILED with %d errors.\n", g_failures);
    return 1;
}
