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
}

static void testAllPresets() {
    std::printf("\n=== Test 2: All 8 Guitar Pedal Breadboard Presets ===\n");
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

        // Realistic electric guitar pickup signal: 0.25V peak at 200Hz
        auto m = measureSine(s, 200.0, 0.25, 9.0, pots);
        std::printf("  [%zu] %-15s | nodes=%2d | rms=%.3fV | peak=[%+.3f,%+.3f]V | THD=%5.1f%% | CPU=%.1f ms/s (%.1f%% RT)\n",
                    i, p.short_name, s.numNodes(), m.rms, m.peak_neg, m.peak_pos, m.thd_pct,
                    m.cpu_ms_per_sec, m.cpu_ms_per_sec / 10.0);

        CHECK(std::isfinite(m.rms) && m.rms > 0.02, "Preset %zu (%s) output too weak (rms=%.5f)", i, p.short_name, m.rms);
        CHECK(std::fabs(m.dc_offset) < 0.05, "Preset %zu (%s) excessive DC offset (%.4f)", i, p.short_name, m.dc_offset);

        // Verify fuzz/distortion pedals actually produce rich harmonics!
        if (i <= 3 || i == 5 || i == 6) {
            CHECK(m.thd_pct > 10.0, "Preset %zu (%s) expected distortion/fuzz THD > 10%%, got %.2f%%",
                  i, p.short_name, m.thd_pct);
        }
        // Verify Blank Board is clean linear bypass
        if (i == 7) {
            CHECK(m.thd_pct < 0.1, "Blank bypass should be clean linear");
        }
    }

    // Verify potentiometer sweeps actually change gain/tone!
    std::printf("\n=== Test 3: Potentiometer & Dying-Battery Sag Response ===\n");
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
