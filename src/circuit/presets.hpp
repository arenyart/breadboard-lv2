#pragma once

#include <cstddef>

namespace breadboard {

struct BreadboardPreset {
    const char* name;
    const char* short_name;
    const char* description;
    const char* pot_labels[4];
    float default_pots[4];
    const char* netlist;
};

constexpr size_t kNumPresets = 30;

inline const BreadboardPreset* getPresets() {
    static const BreadboardPreset kPresets[kNumPresets] = {
        // 0: Bazz Fuss
        {
            "Bazz Fuss (1-Transistor Fuzz)",
            "Bazz Fuss",
            "Minimalist single-transistor silicon fuzz with collector-to-base feedback diode. Thick, gated square-wave sustain.",
            {"Drive", "Volume", "Aux 3", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "W:W2:J3,GN3:black;"
            "P:P1:I3,I4,I2:50k:1,A;"
            "C:C1:H4,H9:4.7u;"
            "Q:Q1:F11,F9,F10:2N5088;"
            "W:W3:J10,GN10:black;"
            "D:D1:I11,I9:1N914;"
            "R:R1:J11,VP11:10k;"
            "C:C2:H11,H18:100n;"
            "W:W4:J19,GN19:black;"
            "P:P2:G19,G21,G18:100k:2,A;"
            "W:W5:H21,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 1: Silicon Fuzz Face
        {
            "Silicon Fuzz Face (BC108)",
            "Si Fuzz Face",
            "Classic 2-transistor direct-coupled NPN silicon Fuzz Face with reverse-log Fuzz emitter bypass and Bias control.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:2.2u;"
            "Q:Q1:F8,F6,F7:BC108;"
            "W:W2:J7,GN7:black;"
            "R:R1:J8,VP8:33k;"
            "W:W3:H8,H12:yellow;"
            "Q:Q2:F14,F12,F13:BC108;"
            "R:R4:G13,G6:100k;"
            "W:W4:E13,F13:blue;"
            "W:W5:A11,GNB11:black;"
            "P:P1:D11,D12,D13:1k:1,C;"
            "C:C2:C12,GNB12:22u;"
            "R:R2:J14,J16:2.2k;"
            "P:P3:I16,I17,I18:10k:3,B;"
            "W:W6:J17,VP17:red;"
            "C:C3:H14,H22:22n;"
            "W:W7:J23,GN23:black;"
            "P:P2:G23,G25,G22:100k:2,A;"
            "W:W8:H25,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 2: Germanium Fuzz Face
        {
            "Germanium Fuzz Face (AC128 PNP)",
            "Ge Fuzz Face",
            "Warm vintage 2-transistor PNP Germanium Fuzz Face with soft Ge knees and realistic collector-base leakage. Cleans up smoothly with Input Trim.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.60f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:2.2u;"
            "Q:Q1:F8,F6,F7:AC128;"
            "W:W2:J7,VP7:red;"
            "R:R1:J8,GN8:33k;"
            "W:W3:H8,H12:yellow;"
            "Q:Q2:F14,F12,F13:AC128;"
            "R:R4:G13,G6:100k;"
            "W:W4:E13,F13:blue;"
            "W:W5:A11,VPB11:red;"
            "P:P1:D11,D12,D13:1k:1,C;"
            "C:C2:C12,VPB12:22u;"
            "R:R2:J14,J16:2.2k;"
            "P:P3:I16,I17,I18:10k:3,B;"
            "W:W6:J17,GN17:black;"
            "C:C3:H14,H22:47n;"
            "W:W7:J23,GN23:black;"
            "P:P2:G23,G25,G22:100k:2,A;"
            "W:W8:H25,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 3: Electra Distortion
        {
            "Electra Distortion (Asym Diodes)",
            "Electra Dist",
            "Classic 2N3904 single-transistor overdrive feeding asymmetric 1N4148 + 1N34A clipping diodes and passive tone stack.",
            {"Drive", "Volume", "Tone", "Aux 4"},
            {0.75f, 0.65f, 0.60f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I7:100n;"
            "Q:Q1:F9,F7,F8:2N3904;"
            "R:R1:H9,H7:2.2M;"
            "R:R2:J9,VP9:10k;"
            "R:R3:E8,GNB8:470;"
            "W:W2:F8,E8:blue;"
            "P:P1:D9,D10,D11:1k:1,C;"
            "W:W3:C8,C11:yellow;"
            "C:C4:C10,GNB10:10u;"
            "C:C2:I9,I16:100n;"
            "D:D1:H16,GN16:1N4148;"
            "D:D2:GN17,H17:1N34A;"
            "W:W5:G16,G17:purple;"
            "R:R4:I17,I21:4.7k;"
            "P:P3:D21,D22,D23:50k:3,B;"
            "W:W6:F21,E21:blue;"
            "C:C3:C22,GNB22:22n;"
            "W:W8:G21,G25:yellow;"
            "W:W9:J26,GN26:black;"
            "P:P2:H26,H28,H25:100k:2,A;"
            "W:W10:I28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 4: LPB-1 Linear Power Booster
        {
            "LPB-1 Power Booster (2N5088)",
            "LPB-1 Boost",
            "Electro-Harmonix style single-transistor common-emitter booster. Adds up to +25 dB of punchy analog grit.",
            {"Boost", "Aux 2", "Aux 3", "Aux 4"},
            {0.65f, 0.50f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I7:100n;"
            "R:R1:J7,VP7:430k;"
            "R:R2:G7,GN7:43k;"
            "Q:Q1:F9,F7,F8:2N5088;"
            "R:R3:J9,VP9:10k;"
            "R:R4:J8,GN8:390;"
            "C:C2:H9,H18:100n;"
            "W:W2:J19,GN19:black;"
            "P:P1:G19,G21,G18:100k:1,A;"
            "W:W3:H21,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 5: Op-Amp Soft Clipper (Tube Screamer style)
        {
            "Op-Amp Overdrive (TL072 + Diodes)",
            "Op-Amp OD",
            "Single-supply TL072 op-amp overdrive with anti-parallel 1N4148 feedback diodes and passive tone filter. Swap diodes for LEDs or Ge!",
            {"Drive", "Level", "Tone", "Aux 4"},
            {0.70f, 0.65f, 0.60f, 0.50f},
            "R:R1:J4,VP4:10k;"
            "R:R2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I8:100n;"
            "R:R3:G8,G4:470k;"
            "O:U1:F8,F12,F15:TL072;"
            "R:R4:E12,E10:4.7k;"
            "W:W2:F12,E12:blue;"
            "C:C2:D10,GNB10:1u;"
            "R:R5:H12,H13:10k;"
            "P:P1:I13,I14,I15:100k:1,A;"
            "W:W3:J14,J15:yellow;"
            "D:D1:G12,G15:1N4148;"
            "D:D2:J15,J12:1N4148;"
            "C:C3:H15,H20:1u;"
            "R:R6:I20,I23:2.2k;"
            "P:P3:D23,D24,D25:20k:3,B;"
            "W:W4:F23,E23:blue;"
            "C:C4:C24,GNB24:47n;"
            "W:W6:G23,G26:yellow;"
            "W:W7:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W8:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 6: ProCo RAT Distortion (LM308 + Dual-Leg Gain + 1N914 Hard Clip + Classic Filter)
        {
            "ProCo RAT Distortion (LM308)",
            "ProCo RAT",
            "Iconic LM308 op-amp distortion with dual 47R/560R gain legs, 1N914 hard clipping to ground, and classic RAT Filter (clockwise = darker). Swap D1/D2 to LED_RED for Turbo RAT!",
            {"Distort", "Volume", "Filter", "Aux 4"},
            {0.75f, 0.70f, 0.35f, 0.50f},
            "R:R1:J4,VP4:100k;"
            "R:R2:I4,GN4:100k;"
            "C:C0:H4,GN5:4.7u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "R:R8:I2,I5:1k;"
            "C:C1:H5,H7:22n;"
            "R:R3:G7,G4:1M;"
            "O:U1:F7,F11,F14:LM308;"
            "P:P1:I11,I12,I14:100k:1,A;"
            "W:W2:J12,J14:yellow;"
            "C:C6:H11,H14:100p;"
            "W:W3:G11,E11:blue;"
            "R:R4:D11,D9:47;"
            "C:C2:C9,GNB9:2.2u;"
            "R:R5:C11,C13:560;"
            "C:C3:B13,GNB13:4.7u;"
            "C:C4:G14,G17:4.7u;"
            "R:R6:H17,H19:1k;"
            "D:D1:I19,GN19:1N914;"
            "D:D2:GN20,I20:1N914;"
            "W:W4:J19,J20:purple;"
            "R:R7:G20,G22:1.5k;"
            "W:W5:F22,D22:blue;"
            "P:P3:E22,E24,E25:100k:3,A;"
            "W:W6:B24,B25:yellow;"
            "C:C5:C24,GNB24:3.3n;"
            "W:W7:D24,F26:yellow;"
            "W:W8:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W9:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 7: Big Muff Pi (3-Stage Sustaining Fuzz + Iconic Mid-Scoop Tone Stack)
        {
            "Big Muff Pi (Fuzz + Scoop Tone)",
            "Big Muff Pi",
            "Wall-of-sound violin-sustain 2N5088 Muff fuzz with feedback diode clipping, iconic passive mid-scoop Tone stack (39k/3.9nF vs 22k/10nF), and recovery stage.",
            {"Sustain", "Volume", "Tone", "Aux 4"},
            {0.80f, 0.65f, 0.55f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I4:100n;"
            "W:W2:J5,GN5:black;"
            "P:P1:I5,I6,I4:100k:1,A;"
            "R:R1:H6,H8:10k;"
            "Q:Q1:F10,F8,F9:2N5088;"
            "R:R2:J10,VP10:10k;"
            "R:R3:I10,I8:470k;"
            "R:R4:G8,GN8:100k;"
            "R:R5:J9,GN9:150;"
            "C:C2:H10,H12:100n;"
            "R:R6:G12,G13:10k;"
            "Q:Q2:F15,F13,F14:2N5088;"
            "R:R7:J15,VP15:10k;"
            "R:R8:I15,I13:470k;"
            "R:R9:J14,GN14:100;"
            "W:W3:H13,E13:blue;"
            "W:W4:G15,E15:blue;"
            "C:C3:D15,D17:100n;"
            "D:D1:C17,C13:1N4148;"
            "D:D2:B13,B17:1N4148;"
            "C:C4:A15,A13:470p;"
            "C:C5:H15,H18:100n;"
            "C:C6:I18,I21:3.9n;"
            "R:R10:J21,GN21:39k;"
            "R:R11:G18,G19:22k;"
            "C:C7:J19,GN19:10n;"
            "P:P3:H19,H20,H21:100k:3,B;"
            "C:C8:G20,G23:100n;"
            "Q:Q3:F25,F23,F24:2N5088;"
            "R:R12:J23,VP23:470k;"
            "R:R13:I23,GN23:100k;"
            "R:R14:J25,VP25:10k;"
            "R:R15:J24,GN24:1.8k;"
            "C:C9:H25,H27:100n;"
            "W:W5:J28,GN28:black;"
            "P:P2:G28,G29,G27:100k:2,A;"
            "W:W6:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 8: Crybaby Inductor Wah (500mH Active RLC Miller-Sweep Wah)
        {
            "Crybaby Inductor Wah (500mH)",
            "Crybaby Wah",
            "Authentic active inductor wah using a 500mH coil and Miller-effect sweep capacitor. Map Pot 1 (Wah) to an expression pedal or MIDI CC in MODEP, or dial in a cocked-wah tone!",
            {"Wah", "Volume", "Q Res", "Aux 4"},
            {0.55f, 0.75f, 0.70f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "R:R1:I2,I5:22k;"
            "C:C1:H5,H8:10n;"
            "Q:Q1:F10,F8,F9:2N3904;"
            "R:R2:J10,VP10:22k;"
            "R:R3:J9,GN9:390;"
            "W:W2:H10,H13:yellow;"
            "Q:Q2:F15,F13,F14:2N3904;"
            "W:W3:J15,VP15:red;"
            "R:R4:J14,GN14:10k;"
            "W:W4:G14,E14:blue;"
            "L:L1:G8,E8:500m;"
            "R:R5:D14,D8:470k;"
            "R:R6:C8,GNB8:100k;"
            "C:C2:B8,GNB9:4.7u;"
            "R:R7:I8,I11:15k;"
            "P:P3:D10,D11,D12:100k:3,B;"
            "W:W5:H11,E11:blue;"
            "W:W6:C10,C8:purple;"
            "W:W7:C11,C12:yellow;"
            "W:W8:A14,A17:yellow;"
            "W:W9:A19,GNB19:black;"
            "P:P1:D17,D18,D19:100k:1,A;"
            "C:C3:J8,J18:10n;"
            "W:W10:I18,E18:orange;"
            "C:C4:I14,I23:220n;"
            "W:W11:J24,GN24:black;"
            "P:P2:G24,G26,G23:100k:2,A;"
            "W:W12:H26,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 9: Green Ringer Octave-Up (Phase Splitter + Full-Wave 1N34A Frequency Doubler)
        {
            "Green Ringer Octave-Up (1N34A)",
            "Octave-Up",
            "Classic Dan Armstrong analog octave-up doubler: 2N5088 phase splitter feeding a full-wave 1N34A Germanium rectifier with clean/octave Mix. Play high up the neck with neck pickup!",
            {"Drive", "Volume", "Oct Mix", "Aux 4"},
            {0.80f, 0.70f, 0.85f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "W:W2:J3,GN3:black;"
            "P:P1:I3,I4,I2:50k:1,A;"
            "C:C1:H4,H6:100n;"
            "Q:Q1:F8,F6,F7:2N5088;"
            "R:R1:J6,VP6:470k;"
            "R:R2:I6,GN6:100k;"
            "R:R3:J8,VP8:10k;"
            "R:R4:J7,GN7:1.5k;"
            "C:C3:H8,H12:100n;"
            "Q:Q2:F14,F12,F13:2N5088;"
            "R:R5:J12,VP12:470k;"
            "R:R6:I12,GN12:470k;"
            "R:R7:J14,VP14:10k;"
            "R:R8:J13,GN13:10k;"
            "C:C4:H14,H17:2.2u;"
            "R:R9:G17,GN17:22k;"
            "D:D1:I17,I20:1N34A;"
            "W:W3:G13,E13:blue;"
            "C:C5:D13,D16:2.2u;"
            "R:R12:D16,D17:10k;"
            "R:R10:C17,GNB17:22k;"
            "D:D2:B17,B20:1N34A;"
            "W:W4:F20,E20:purple;"
            "R:R11:J20,GN20:47k;"
            "C:C6:H20,GN21:1n;"
            "C:C7:G20,G24:100n;"
            "W:W5:A16,A22:yellow;"
            "W:W6:E22,F22:blue;"
            "P:P3:H22,H23,H24:100k:3,B;"
            "W:W7:I23,I26:yellow;"
            "W:W8:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W9:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 10: Dallas Rangemaster Treble Booster (AC128 PNP Germanium)
        {
            "Dallas Rangemaster (AC128 Ge)",
            "Rangemaster",
            "Iconic 1960s PNP Germanium Treble Booster with continuous Range control (CCW = classic bright 4.7nF treble bite, CW = fat full-range Ge boost).",
            {"Boost", "Aux 2", "Range", "Aux 4"},
            {0.75f, 0.50f, 0.15f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I8:4.7n;"
            "C:C2:H2,H4:47n;"
            "P:P3:G4,G5,G8:50k:3,B;"
            "W:W2:J4,J5:yellow;"
            "Q:Q1:F10,F8,F9:AC128;"
            "R:R1:J8,VP8:68k;"
            "R:R2:G8,GN8:470k;"
            "R:R3:J9,VP9:1.8k;"
            "C:C3:I9,VP10:47u;"
            "R:R4:J10,GN10:10k;"
            "C:C4:H10,H18:10n;"
            "W:W3:J19,GN19:black;"
            "P:P1:G19,G21,G18:100k:1,A;"
            "W:W4:H21,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 11: 3-Band Amp Tone Stack + Preamp (Bass / Mid / Treble / Level)
        {
            "3-Band Amp Tone Stack (TMB)",
            "Amp Tone TMB",
            "Classic Fender/Marshall passive Bass-Mid-Treble tone stack with TL072 recovery preamp using all 4 knobs. Great for sculpting pedals or building an amp-in-a-box!",
            {"Bass", "Mid", "Treble", "Level"},
            {0.55f, 0.50f, 0.60f, 0.65f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "R:R3:I2,I6:33k;"
            "C:C1:H2,H12:470p;"
            "C:C2:H6,H9:22n;"
            "C:C3:G6,G10:22n;"
            "W:W2:F10,E10:blue;"
            "W:W3:A9,GNB9:black;"
            "P:P2:D9,D10,D11:25k:2,B;"
            "W:W4:C10,C11:yellow;"
            "P:P1:I10,I11,I9:250k:1,A;"
            "P:P3:G11,G13,G12:250k:3,B;"
            "C:C4:H13,H18:100n;"
            "R:R1:J20,VP20:10k;"
            "R:R2:I20,GN20:10k;"
            "C:C0:H20,GN21:10u;"
            "R:R4:G18,G20:1M;"
            "O:U1:F18,F22,F24:TL072;"
            "R:R5:I22,I24:47k;"
            "R:R6:E22,E20:6.8k;"
            "W:W5:G22,E22:blue;"
            "C:C5:D20,GNB20:2.2u;"
            "C:C6:H24,H26:1u;"
            "W:W6:J27,GN27:black;"
            "P:P4:G27,G29,G26:100k:4,A;"
            "W:W7:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 12: Fetzer Valve / 2-Stage JFET Overdrive (J201 + 2N5457)
        {
            "JFET Valve Overdrive (J201 + 2N5457)",
            "JFET Valve OD",
            "Warm 2-stage Tweed/Blackface-inspired JFET overdrive using J201 and 2N5457 transistors. Quadratic channel saturation and gate-junction grid compression yield lush tube-like 2nd-harmonic crunch.",
            {"Drive", "Volume", "Tone", "Aux 4"},
            {0.75f, 0.65f, 0.60f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:J6,GN6:1M;"
            "J:J1:F8,F6,F7:J201;"
            "R:R2:J8,VP8:12k;"
            "R:R3:J7,GN7:1k;"
            "C:C2:I7,GN8:22u;"
            "C:C3:H8,H11:100n;"
            "W:W2:J12,GN12:black;"
            "P:P1:I12,I13,I11:100k:1,A;"
            "R:R4:G13,G15:10k;"
            "R:R5:J15,GN15:1M;"
            "J:J2:F17,F15,F16:2N5457;"
            "R:R6:J17,VP17:5.6k;"
            "R:R7:J16,GN16:1k;"
            "C:C4:I16,GN17:10u;"
            "C:C5:H17,H21:100n;"
            "R:R8:I21,I23:4.7k;"
            "W:W3:F23,E23:blue;"
            "P:P3:D23,D24,D25:50k:3,B;"
            "C:C6:C24,GNB24:22n;"
            "W:W4:G23,G26:yellow;"
            "W:W5:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W6:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 13: MOSFET Boost & Asymmetric Overdrive (BS170 SHO / OCD Style)
        {
            "MOSFET Boost / OD (BS170 SHO)",
            "MOSFET Boost",
            "High-impedance 5M-ohm BS170 MOSFET boost inspired by the Z.Vex SHO with Crackle/Gain source bypass plus a blendable diode-wired BS170 asymmetric MOSFET clipper (Bite).",
            {"Crackle", "Volume", "Bite", "Aux 4"},
            {0.75f, 0.55f, 0.65f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:J6,VP6:10M;"
            "R:R2:G6,GN6:10M;"
            "M:M1:F8,F6,F7:BS170;"
            "R:R3:J8,VP8:3.9k;"
            "R:R4:J7,GN7:1.5k;"
            "W:W2:F7,E7:blue;"
            "P:P1:D9,D8,D7:5k:1,C;"
            "C:C2:C8,GNB8:10u;"
            "C:C3:H8,H14:100n;"
            "R:R5:I14,I17:4.7k;"
            "W:W4:F17,E17:blue;"
            "P:P3:D19,D18,D17:10k:3,C;"
            "M:M2:B18,C18,B21:BS170;"
            "W:W5:A21,GNB21:black;"
            "W:W6:G17,G24:yellow;"
            "W:W7:J25,GN25:black;"
            "P:P2:H25,H27,H24:100k:2,A;"
            "W:W8:I27,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 14: Optical Vactrol Tremolo (J201 + OPTO_LFO + 2N5088)
        {
            "Optical Tremolo (Vactrol LFO)",
            "Opto Tremolo",
            "Classic Blackface/Demeter-style optical tremolo. A J201 high-Z preamp feeds an LFO-driven CdS Vactrol shunt cell with authentic asymmetric phosphor decay and 2N5088 makeup gain.",
            {"Rate", "Volume", "Depth", "Aux 4"},
            {0.45f, 0.70f, 0.85f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:J6,GN6:1M;"
            "J:J1:F8,F6,F7:J201;"
            "R:R2:J8,VP8:10k;"
            "R:R3:J7,GN7:1k;"
            "C:C2:H8,H12:100n;"
            "R:R4:I12,I15:22k;"
            "V:V1:G15,GN15:OPTO_LFO:1,3;"
            "C:C3:H15,H19:100n;"
            "R:R5:J19,VP19:470k;"
            "R:R6:I19,GN19:100k;"
            "Q:Q1:F21,F19,F20:2N5088;"
            "R:R7:J21,VP21:10k;"
            "R:R8:J20,GN20:1.8k;"
            "C:C4:H21,H25:100n;"
            "W:W2:J26,GN26:black;"
            "P:P2:G26,G28,G25:100k:2,A;"
            "W:W3:H28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 15: Optical Feedback Compressor (4-Pin VTL5C1 + TL072)
        {
            "Optical Compressor (VTL5C1 Vactrol)",
            "Opto Comp",
            "True circuit-driven LA-2A/Diamond-style optical feedback compressor. A TL072 recovery amp drives the physical LED inside a 4-pin VTL5C1 Vactrol to smoothly clamp loud transients.",
            {"Comp", "Level", "Aux 3", "Aux 4"},
            {0.85f, 0.65f, 0.50f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:H6,H8:15k;"
            "W:W2:F8,E8:blue;"
            "C:C2:G8,G11:100n;"
            "R:R2:J11,J4:1M;"
            "O:U1:F11,F14,F17:TL072;"
            "R:R3:I14,I17:47k;"
            "R:R4:H14,H12:4.7k;"
            "C:C3:G12,GN12:4.7u;"
            "C:C4:G17,G25:1u;"
            "W:W3:J26,GN26:black;"
            "P:P2:H26,H28,H25:100k:2,A;"
            "W:W4:I28,I30:green;"
            "X:OUT1:J30,GN30:OUT;"
            "W:W5:F17,E17:yellow;"
            "C:C5:D17,D19:2.2u;"
            "W:W6:A20,GNB20:black;"
            "P:P1:C20,C21,C19:10k:1,A;"
            "R:R5:D21,D23:220;"
            "D:D1:GNB23,B23:1N4148;"
            "V:V1:D8,GNB8,C23,GNB23:VTL5C1"
        },

        // 16: Klon Centaur (Dual-Path Clean Blend + 1N34A Ge Hard Clip + Treble)
        {
            "Klon Centaur (Dual-Path Ge Overdrive)",
            "Klon Centaur",
            "Legendary transparent overdrive with true dual-gang Gain control (P1A + P1B) blending a sparkling clean boost path with a mid-focused TL072 + 1N34A Germanium hard-clipped path into an inverting TL072 summing amp and Treble control.",
            {"Gain", "Output", "Treble", "Aux 4"},
            {0.65f, 0.65f, 0.60f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "W:W_vr:F4,E4:red;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I7:100n;"
            "R:R1:G7,G4:100k;"
            "O:U1:F7,F10,F12:TL072;"
            "P:P1B:I10,I11,I12:100k:1,B;"
            "W:W2:J11,J12:yellow;"
            "C:C9:J10,G12:390p;"
            "R:R2:H10,H9:4.7k;"
            "C:C2:G9,GN9:100n;"
            "C:C3:H12,H14:1u;"
            "R:R3:G14,G15:1k;"
            "D:D1:I15,GN15:1N34A;"
            "D:D2:GN16,I16:1N34A;"
            "W:W3:H15,H16:purple;"
            "C:C5:G16,G19:1u;"
            "R:R4:H19,H22:15k;"
            "W:W5:H7,E7:blue;"
            "C:C4:D7,D9:100n;"
            "P:P1A:C9,C10,C11:100k:1,B;"
            "W:W6:A11,GNB11:black;"
            "C:C8:B10,B19:1u;"
            "R:R5:C19,C22:22k;"
            "W:W7:E22,G22:blue;"
            "W:W9:D4,D21:red;"
            "W:W10:E21,G21:red;"
            "O:U2:F21,F22,F24:TL072;"
            "R:R7:I22,I24:47k;"
            "C:C7:H24,H25:1u;"
            "R:R8:G25,G26:6.8k;"
            "W:W11:F26,E26:blue;"
            "P:P3:D26,D27,D28:25k:3,B;"
            "C:C6:C27,GNB27:18n;"
            "W:W13:J27,GN27:black;"
            "P:P2:I27,I29,I26:100k:2,A;"
            "W:W14:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 17: Marshall Bluesbreaker Mk1 (Twin TL072 + 4-Diode Series-Paired Soft Clip)
        {
            "Marshall Bluesbreaker (4-Diode OD)",
            "Bluesbreaker",
            "Classic Mk1 Bluesbreaker transparent overdrive. Two cascaded TL072 gain stages with four series-paired 1N4148 soft-clipping diodes in the feedback loop for doubled JTM45-style dynamic headroom and sparkle.",
            {"Gain", "Volume", "Tone", "Aux 4"},
            {0.70f, 0.65f, 0.60f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:10n;"
            "R:R1:G6,G4:1M;"
            "O:U1:F6,F8,F10:TL072;"
            "R:R2:I8,I10:22k;"
            "R:R3:H8,H7:10k;"
            "C:C2:G7,GN7:100n;"
            "R:R4:G10,G12:10k;"
            "O:U2:F12,F14,F19:TL072;"
            "R:R5:H14,H13:3.3k;"
            "C:C3:G13,GN13:100n;"
            "R:R6:J14,J15:10k;"
            "P:P1:I15,I17,I19:100k:1,A;"
            "W:W2:J17,J19:yellow;"
            "W:W3:G14,E14:blue;"
            "W:W4:G19,E19:blue;"
            "D:D1:D14,D16:1N4148;"
            "D:D2:C16,C19:1N4148;"
            "D:D3:B19,B17:1N4148;"
            "D:D4:A17,A14:1N4148;"
            "C:C4:C14,D19:100p;"
            "C:C5:H19,H21:100n;"
            "R:R7:I21,I23:10k;"
            "W:W5:F23,E23:blue;"
            "P:P3:D23,D24,D25:25k:3,B;"
            "C:C6:C24,GNB24:22n;"
            "W:W6:G23,G26:yellow;"
            "W:W7:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W8:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 18: Ibanez Tube Screamer (TS808: JRC4558 + 720Hz Mid-Hump + Active Tone)
        {
            "Ibanez Tube Screamer (TS808)",
            "Tube Screamer",
            "Iconic TS808 overdrive with JRC4558 op-amp, 720 Hz mid-hump gain stage, anti-parallel 1N4148 feedback soft-clipping, and active post-clip Tone stage.",
            {"Drive", "Level", "Tone", "Aux 4"},
            {0.70f, 0.65f, 0.55f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I7:22n;"
            "R:R1:G7,G4:510k;"
            "O:U1:F7,F10,F13:JRC4558;"
            "W:W2:I10,E10:blue;"
            "W:W4:H13,E13:blue;"
            "C:C3:D10,D13:51p;"
            "R:R2:C10,C8:4.7k;"
            "C:C2:B8,GNB8:47n;"
            "R:R3:H10,H11:15k;"
            "P:P1:I11,I12,I13:500k:1,A;"
            "W:W3:J12,J13:yellow;"
            "D:D1:G10,G13:1N4148;"
            "D:D2:J13,J10:1N4148;"
            "R:R4:C13,C16:1k;"
            "C:C4:B16,GNB16:220n;"
            "W:W5:E16,F16:yellow;"
            "R:R5:H16,H19:10k;"
            "O:U2:F19,F21,F24:JRC4558;"
            "W:W6:G19,E19:blue;"
            "W:W7:G21,E21:blue;"
            "P:P3:D19,D20,D21:20k:3,B;"
            "R:R7:C20,C18:220;"
            "C:C5:B18,GNB18:220n;"
            "R:R8:I21,I24:1k;"
            "C:C6:H24,H26:1u;"
            "W:W8:J27,GN27:black;"
            "P:P2:G27,G29,G26:100k:2,A;"
            "W:W9:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 19: Harmonic Percolator (PNP Ge + NPN Si + SPDT Diode Clip Switch)
        {
            "Harmonic Percolator (Ge+Si + Clip Sw)",
            "Percolator",
            "Cult-classic Interfax HP-1 odd/even harmonic fuzz pairing an AC128 PNP Germanium front-end with a 2N3904 NPN Silicon stage. Knob 4 flips SPDT switch S1 to engage/lift the 1N34A clipping diodes!",
            {"Harmonics", "Balance", "Aux 3", "Clip Sw"},
            {0.80f, 0.65f, 0.50f, 0.20f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "W:W2:J3,GN3:black;"
            "P:P1:I3,I4,I2:50k:1,A;"
            "C:C1:H4,H7:100n;"
            "Q:Q1:F9,F7,F8:AC128;"
            "R:R3:J8,VP8:4.7k;"
            "R:R2:J7,VP7:22k;"
            "W:W3:H9,H12:yellow;"
            "R:R4:G12,GN12:10k;"
            "Q:Q2:F14,F12,F13:2N3904;"
            "R:R5:J14,VP14:3.3k;"
            "R:R6:J13,GN13:1.5k;"
            "W:W4:G13,E13:blue;"
            "C:C2:D13,GNB13:4.7u;"
            "W:W5:G7,E7:blue;"
            "R:R1:C13,C7:100k;"
            "C:C3:H14,H17:100n;"
            "R:R7:I17,I20:1k;"
            "S:S1:H20,H21,H22:A:4;"
            "D:D1:J21,GN21:1N34A;"
            "D:D2:GN22,I21:1N34A;"
            "W:W6:G20,G25:yellow;"
            "W:W7:J26,GN26:black;"
            "P:P2:H26,H28,H25:100k:2,A;"
            "W:W8:I28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 20: Tone Bender MkII (3x AC128 PNP Germanium Fuzz)
        {
            "Tone Bender MkII (3x AC128 Ge Fuzz)",
            "Tone Bender",
            "Sola Sound MkII 3-transistor PNP Germanium fuzz. Cascaded AC128 preamp driving a direct-coupled Ge fuzz pair with external Bias trim for thick, singing 60s sustain.",
            {"Attack", "Level", "Bias", "Aux 4"},
            {0.85f, 0.65f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I5:4.7u;"
            "Q:Q1:F7,F5,F6:AC128;"
            "W:W2:J6,VP6:red;"
            "R:R1:H7,H5:100k;"
            "R:R2:J7,GN7:10k;"
            "C:C2:I7,I10:10n;"
            "W:W3:J11,GN11:black;"
            "P:P1:H11,H12,H10:100k:1,A;"
            "C:C2b:I12,I13:100n;"
            "Q:Q2:F15,F13,F14:AC128;"
            "W:W5:J14,VP14:red;"
            "R:R3:J15,GN15:47k;"
            "W:W6:H15,H17:yellow;"
            "Q:Q3:F19,F17,F18:AC128;"
            "R:R4:G18,G13:100k;"
            "R:R5:J18,VP18:470;"
            "W:W7:I18,E18:blue;"
            "C:C3:D18,VPB18:22u;"
            "R:R6:J19,J21:2.2k;"
            "P:P3:I21,I22,I23:10k:3,B;"
            "W:W8:J22,GN22:black;"
            "C:C4:H19,H25:22n;"
            "W:W9:J26,GN26:black;"
            "P:P2:G26,G28,G25:100k:2,A;"
            "W:W10:H28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 21: Colorsound Power Boost (3-BJT Overdrive + Active Baxandall Bass/Treble)
        {
            "Colorsound Power Boost (Baxandall EQ)",
            "Power Boost",
            "David Gilmour's iconic 3-transistor BC108 boost/overdrive with variable emitter-bypass Gain and an active Baxandall Bass & Treble EQ stage.",
            {"Gain", "Volume", "Bass", "Treble"},
            {0.70f, 0.65f, 0.55f, 0.55f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I5:100n;"
            "Q:Q1:F7,F5,F6:BC108;"
            "R:R1:J5,VP5:100k;"
            "R:R2:H5,GN5:47k;"
            "R:R3:J7,VP7:8.2k;"
            "R:R4:J6,GN6:2.7k;"
            "W:W2:H7,H9:yellow;"
            "Q:Q2:F11,F9,F10:BC108;"
            "R:R5:J11,VP11:3.9k;"
            "R:R6:J10,GN10:1.5k;"
            "W:W3:G10,E10:blue;"
            "P:P1:D8,D9,D10:10k:1,C;"
            "C:C2:C9,GNB9:22u;"
            "C:C3:H11,H13:1u;"
            "R:R7:I13,I15:10k;"
            "P:P3:G17,G16,G15:100k:3,B;"
            "C:C4:J15,J16:47n;"
            "C:C5:I16,I17:47n;"
            "R:R8:H17,H23:10k;"
            "R:R9:H16,H20:10k;"
            "W:W5:G13,E13:blue;"
            "C:C7:D13,D15:2.2n;"
            "P:P4:C17,C16,C15:100k:4,B;"
            "C:C8:D17,D23:2.2n;"
            "W:W6:B16,B20:purple;"
            "W:W7:E20,G20:blue;"
            "W:W8:E23,G23:blue;"
            "Q:Q3:F22,F20,F21:BC108;"
            "R:R10:J22,VP22:4.7k;"
            "R:R11:J21,GN21:100;"
            "R:R12:I22,I20:220k;"
            "C:C6:H22,H23:2.2u;"
            "C:C9:I23,I25:1u;"
            "W:W9:J26,GN26:black;"
            "P:P2:G26,G28,G25:100k:2,A;"
            "W:W10:H28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 22: Uni-Vibe (Twin Optical All-Pass Chorus / Vibrato)
        {
            "Uni-Vibe (Optical All-Pass Phase)",
            "Uni-Vibe",
            "Psychedelic optical phase-shifter with twin staggered TL072 all-pass stages swept by OPTO_LFO photocells. Knob 4 switches S1 between Chorus (deep throb) and Vibrato (pure pitch warble).",
            {"Speed", "Volume", "Intensity", "Chorus/Vib"},
            {0.45f, 0.70f, 0.85f, 0.25f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "W:W_vr1:F4,E4:red;"
            "W:W_vr2:D4,D9:red;"
            "W:W_vr3:C9,C17:red;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:G6,G4:470k;"
            "O:U1:F8,F10,F12:TL072;"
            "R:R2:J6,J10:10k;"
            "R:R3:I10,I12:10k;"
            "C:C2:H6,H8:15n;"
            "W:W2:G8,E8:blue;"
            "V:V1:D8,D9:OPTO_LFO:1,3;"
            "O:U2:F16,F18,F20:TL072;"
            "R:R4:J12,J18:10k;"
            "R:R5:I18,I20:10k;"
            "C:C3:H12,H16:68n;"
            "W:W3:G16,E16:blue;"
            "V:V2:D16,D17:OPTO_LFO:1,3;"
            "W:W4:F6,E6:blue;"
            "C:C5:D6,D22:1u;"
            "W:W5:E22,G22:blue;"
            "S:S1:H22,H23,H24:A:4;"
            "R:R7:I23,I26:15k;"
            "C:C4:G20,G25:1u;"
            "R:R6:H25,H26:15k;"
            "W:W6:J27,GN27:black;"
            "P:P2:G27,G29,G26:100k:2,A;"
            "W:W7:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 23: Optical Auto-Wah (Mutron-style Envelope Filter)
        {
            "Optical Auto-Wah (Envelope Filter)",
            "Auto-Wah",
            "Funky Mutron-style resonant bandpass filter swept dynamically by a VTL5C1 optical envelope follower. Pick softly for warm lows, dig in for vocal quack!",
            {"Sens", "Volume", "Peak", "Aux 4"},
            {0.75f, 0.70f, 0.75f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "W:W_vr1:F4,E4:red;"
            "W:W_vr2:D4,D9:red;"
            "W:W_vr3:C9,C16:red;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I5:100n;"
            "R:R1:G5,G4:1M;"
            "R:R2:I5,I8:22k;"
            "R:R3:J8,J4:100k;"
            "O:U1:F10,F12,F14:TL072;"
            "W:W2:H10,H4:red;"
            "C:C2:H8,H12:10n;"
            "C:C3:G8,G14:10n;"
            "W:W3:F12,E12:blue;"
            "W:W4:F14,E14:blue;"
            "R:R4:D12,D13:47k;"
            "P:P3:C13,C15,C14:200k:3,B;"
            "W:W_q:B15,B14:yellow;"
            "W:W5:F8,E8:blue;"
            "W:W6:F5,E5:blue;"
            "C:C4:C5,C17:100n;"
            "W:W7:E17,G17:blue;"
            "W:W8:E16,G16:red;"
            "R:R5:H17,H16:470k;"
            "O:U2:F17,F19,F21:TL072;"
            "R:R6:I19,I18:2.2k;"
            "C:C5:H18,GN18:4.7u;"
            "R:R7:J19,J20:10k;"
            "P:P1:I20,I22,I21:100k:1,A;"
            "W:W9:J22,J21:yellow;"
            "C:C6:G21,G23:2.2u;"
            "D:D1:GN23,H23:1N4148;"
            "D:D2:I23,I24:1N4148;"
            "C:C7:H24,GN24:1u;"
            "R:R8:G24,GN25:47k;"
            "W:W10:F24,E24:purple;"
            "R:R9:D24,D22:180;"
            "V:V1:D8,D9,C22,GNB22:VTL5C1;"
            "C:C8:H14,H26:1u;"
            "W:W11:J27,GN27:black;"
            "P:P2:G27,G29,G26:100k:2,A;"
            "W:W12:H29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 24: Lo-Fi Analog Delay (PT2399 + Feedback + Tape Tone + Mix)
        {
            "Lo-Fi Analog Delay (PT2399)",
            "PT2399 Delay",
            "Warm analog-voiced PT2399 delay (25-420 ms) with real breadboard feedback loop, progressive dark repeat Tone filter, compander soft saturation, and Dry/Wet Mix.",
            {"Time", "Mix", "Repeats", "Tone"},
            {0.40f, 0.50f, 0.55f, 0.60f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I5:100n;"
            "R:R1:H5,H7:12k;"
            "B:B1:F7,F13:PT2399:1;"
            "C:C2:H13,H16:1u;"
            "R:R_t:I16,I18:1k;"
            "W:W2:G18,E18:blue;"
            "P:P4:D18,D19,D20:25k:4,B;"
            "C:C3:C19,GNB19:22n;"
            "W:W3:J21,GN21:black;"
            "P:P3:H21,H22,H18:10k:3,B;"
            "R:R2:I22,I7:4.7k;"
            "W:W4:G5,E5:blue;"
            "R:R3:D5,D25:10k;"
            "W:W5:E25,G25:yellow;"
            "R:R4:J18,J27:2.2k;"
            "P:P2:H25,H26,H27:50k:2,B;"
            "W:W6:I26,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 25: BBD Analog Chorus (MN3005 + TL072 Mixer)
        {
            "BBD Analog Chorus (MN3005)",
            "BBD Chorus",
            "Lush CE-2 style MN3005 Bucket-Brigade analog chorus with modulated 2-14 ms delay line, warm repeat anti-aliasing filter, Dry/Wet Mix, and TL072 recovery stage.",
            {"Rate", "Mix", "Depth", "Tone"},
            {0.45f, 0.50f, 0.70f, 0.65f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:J6,GN6:100k;"
            "B:B1:F6,F13:MN3005:1,3;"
            "C:C2:H13,H16:1u;"
            "R:R2:I16,I18:2.2k;"
            "W:W2:G18,E18:blue;"
            "P:P4:D18,D19,D20:25k:4,B;"
            "C:C3:C19,GNB19:22n;"
            "W:W3:G6,E6:blue;"
            "C:C4:D6,D15:1u;"
            "W:W4:E15,G15:yellow;"
            "R:R7:J15,J19:10k;"
            "R:R8:J18,J21:10k;"
            "P:P2:I19,I20,I21:50k:2,B;"
            "C:C5:H20,H22:1u;"
            "R:R3:G22,G4:470k;"
            "O:U1:F22,F24,F26:TL072;"
            "R:R4:I24,I26:10k;"
            "R:R5:H24,H23:22k;"
            "C:C6:G23,GN23:4.7u;"
            "C:C7:H26,H28:1u;"
            "R:R6:I28,I30:1k;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 26: Tycobrahe Octavia (Center-Tapped Transformer + 1N34A Octave Fuzz)
        {
            "Tycobrahe Octavia (Xfmr Octave Fuzz)",
            "Octavia",
            "Legendary Band of Gypsys octave-up fuzz! A 2N5088 driver feeds a real center-tapped audio transformer (XFMR_CT) into dual 1N34A Germanium full-wave rectifier diodes and a fuzz recovery stage.",
            {"Boost", "Volume", "Aux 3", "Aux 4"},
            {0.80f, 0.65f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I4:100n;"
            "W:W2:J5,GN5:black;"
            "P:P1:H5,H6,H4:50k:1,A;"
            "C:C2:I6,I8:100n;"
            "Q:Q1:F10,F8,F9:2N5088;"
            "R:R1:H10,H8:470k;"
            "R:R2:G8,GN8:100k;"
            "R:R3:J10,VP10:2.2k;"
            "R:R4:J9,GN9:220;"
            "C:C3:G10,G12:4.7u;"
            "T:T1:F12,GN12,F15,GN16,F17:XFMR_CT;"
            "D:D1:H15,H19:1N34A;"
            "D:D2:G17,G19:1N34A;"
            "R:R5:J19,GN19:4.7k;"
            "C:C4:I19,I21:100n;"
            "Q:Q2:F23,F21,F22:2N5088;"
            "R:R6:H23,H21:470k;"
            "R:R7:J23,VP23:10k;"
            "R:R8:J22,GN22:470;"
            "C:C5:G23,G26:100n;"
            "W:W3:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W4:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 27: MXR Dyna Comp (CA3080 OTA Compressor)
        {
            "MXR Dyna Comp (CA3080 OTA Comp)",
            "Dyna Comp",
            "Classic country-twang and singing-sustain OTA compressor! A CA3080 Operational Transconductance Amplifier's Iabc bias current is dynamically starved by a real sidechain envelope detector.",
            {"Sensitivity", "Output", "Aux 3", "Aux 4"},
            {0.70f, 0.70f, 0.50f, 0.50f},
            "R:R_v1:J4,VP4:10k;"
            "R:R_v2:I4,GN4:10k;"
            "C:C0:H4,GN5:10u;"
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I5:100n;"
            "R:R1:H5,H7:22k;"
            "R:R2:G7,G4:1k;"
            "W:W2:J8,J4:red;"
            "A:A1:F7,F8,F11,E12:CA3080;"
            "R:R3:I11,I4:27k;"
            "R:R_abc:D12,VPB12:18k;"
            "W:W3:G11,E11:blue;"
            "C:C3:D11,D14:2.2u;"
            "Q:Q1:E16,E14,E15:2N3904;"
            "R:R4:C16,C14:470k;"
            "R:R5:D16,VPB16:10k;"
            "R:R6:D15,GNB15:330;"
            "C:C4:B16,B18:1u;"
            "W:W4:A19,GNB19:black;"
            "P:P1:C19,C20,C18:50k:1,A;"
            "C:C5:D20,D22:1u;"
            "D:D1:GNB22,C22:1N4148;"
            "D:D2:B22,B23:1N4148;"
            "C:C6:C23,GNB23:4.7u;"
            "R:R7:D23,GNB24:100k;"
            "R:R8:E23,E25:10k;"
            "Q:Q2:D27,D25,D26:2N3904;"
            "W:W5:A26,GNB26:black;"
            "W:W6:C27,C12:purple;"
            "C:C2:H11,H25:1u;"
            "W:W7:J26,GN26:black;"
            "P:P2:G26,G28,G25:100k:2,A;"
            "W:W8:H28,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 28: Valvecaster 9V Tube Overdrive (Dual 12AU7 Starved-Plate Triode)
        {
            "Valvecaster 9V Tube OD (12AU7)",
            "Valvecaster",
            "Matsumin's famous 9V starved-plate vacuum tube overdrive! Dual cascaded 12AU7 triode stages deliver warm, asymmetrical 2nd-harmonic compression and organic amp-like sag.",
            {"Gain", "Volume", "Tone", "Aux 4"},
            {0.85f, 0.70f, 0.60f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,J2:orange;"
            "C:C1:I2,I6:100n;"
            "R:R1:J6,GN6:1M;"
            "E:E1:F8,F6,F7:12AU7;"
            "R:R2:J8,VP8:33k;"
            "R:R3:J7,GN7:470;"
            "W:W2:G7,E7:blue;"
            "C:C2:D7,GNB7:22u;"
            "C:C3:H8,H11:47n;"
            "W:W3:J12,GN12:black;"
            "P:P1:I12,I13,I11:100k:1,A;"
            "C:C4:H13,H16:47n;"
            "R:R4:J16,GN16:1M;"
            "E:E2:F18,F16,F17:12AU7;"
            "R:R5:J18,VP18:33k;"
            "R:R6:J17,GN17:470;"
            "W:W4:G17,E17:blue;"
            "C:C5:D17,GNB17:22u;"
            "C:C6:H18,H21:47n;"
            "R:R7:I21,I23:10k;"
            "W:W5:F23,E23:blue;"
            "P:P3:D23,D24,D25:50k:3,B;"
            "C:C7:C24,GNB24:10n;"
            "W:W6:G23,G26:yellow;"
            "W:W7:J27,GN27:black;"
            "P:P2:H27,H29,H26:100k:2,A;"
            "W:W8:I29,I30:green;"
            "X:OUT1:J30,GN30:OUT"
        },

        // 29: Blank Breadboard (Bypass Jumper)
        {
            "Blank Breadboard (Bypass Wire)",
            "Blank Board",
            "Clean IN-to-OUT jumper wire on an empty breadboard. Ready to prototype your own guitar effect from scratch!",
            {"Pot 1", "Pot 2", "Pot 3", "Pot 4"},
            {0.50f, 0.50f, 0.50f, 0.50f},
            "X:IN1:J1,GN1:IN;"
            "W:W1:I1,I30:orange;"
            "X:OUT1:J30,GN30:OUT"
        }
    };
    return kPresets;
}

} // namespace breadboard
