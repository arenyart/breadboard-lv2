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

constexpr size_t kNumPresets = 19;

inline const BreadboardPreset* getPresets() {
    static const BreadboardPreset kPresets[kNumPresets] = {
        // 0: Bazz Fuss
        {
            "Bazz Fuss (1-Transistor Fuzz)",
            "Bazz Fuss",
            "Minimalist single-transistor silicon fuzz with collector-to-base feedback diode. Thick, gated square-wave sustain.",
            {"Drive", "Volume", "Aux 3", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "W:W2:A3,GN3:black;"
            "P:P1:B3,B4,B2:50k:1,A;"
            "C:C1:C4,C9:4.7u;"
            "Q:Q1:E11,E9,E10:2N5088;"
            "W:W3:A10,GN10:black;"
            "D:D1:B11,B9:1N914;"
            "R:R1:A11,VP11:10k;"
            "C:C2:C11,C18:100n;"
            "W:W4:A19,GN19:black;"
            "P:P2:D19,D21,D18:100k:2,A;"
            "W:W5:C21,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 1: Silicon Fuzz Face
        {
            "Silicon Fuzz Face (BC108)",
            "Si Fuzz Face",
            "Classic 2-transistor direct-coupled NPN silicon Fuzz Face with reverse-log Fuzz emitter bypass and Bias control.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:2.2u;"
            "Q:Q1:E8,E6,E7:BC108;"
            "W:W2:A7,GN7:black;"
            "R:R1:A8,VP8:33k;"
            "W:W3:C8,C12:yellow;"
            "Q:Q2:E14,E12,E13:BC108;"
            "R:R4:D13,D6:100k;"
            "W:W4:F13,E13:blue;"
            "W:W5:J11,GNB11:black;"
            "P:P1:G11,G12,G13:1k:1,C;"
            "C:C2:H12,GNB12:22u;"
            "R:R2:A14,A16:2.2k;"
            "P:P3:B16,B17,B18:10k:3,B;"
            "W:W6:A17,VP17:red;"
            "C:C3:C14,C22:22n;"
            "W:W7:A23,GN23:black;"
            "P:P2:D23,D25,D22:100k:2,A;"
            "W:W8:C25,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 2: Germanium Fuzz Face
        {
            "Germanium Fuzz Face (AC128 PNP)",
            "Ge Fuzz Face",
            "Warm vintage 2-transistor PNP Germanium Fuzz Face with soft Ge knees and realistic collector-base leakage. Cleans up smoothly with Input Trim.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.60f, 0.50f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:2.2u;"
            "Q:Q1:E8,E6,E7:AC128;"
            "W:W2:A7,VP7:red;"
            "R:R1:A8,GN8:33k;"
            "W:W3:C8,C12:yellow;"
            "Q:Q2:E14,E12,E13:AC128;"
            "R:R4:D13,D6:100k;"
            "W:W4:F13,E13:blue;"
            "W:W5:J11,VPB11:red;"
            "P:P1:G11,G12,G13:1k:1,C;"
            "C:C2:H12,VPB12:22u;"
            "R:R2:A14,A16:2.2k;"
            "P:P3:B16,B17,B18:10k:3,B;"
            "W:W6:A17,GN17:black;"
            "C:C3:C14,C22:47n;"
            "W:W7:A23,GN23:black;"
            "P:P2:D23,D25,D22:100k:2,A;"
            "W:W8:C25,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 3: Electra Distortion
        {
            "Electra Distortion (Asym Diodes)",
            "Electra Dist",
            "Classic 2N3904 single-transistor overdrive feeding asymmetric 1N4148 + 1N34A clipping diodes and passive tone stack.",
            {"Drive", "Volume", "Tone", "Aux 4"},
            {0.75f, 0.65f, 0.60f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B7:100n;"
            "Q:Q1:E9,E7,E8:2N3904;"
            "R:R1:C9,C7:2.2M;"
            "R:R2:A9,VP9:10k;"
            "R:R3:F8,GNB8:470;"
            "W:W2:E8,F8:blue;"
            "P:P1:G9,G10,G11:1k:1,C;"
            "W:W3:H8,H11:yellow;"
            "C:C4:H10,GNB10:10u;"
            "C:C2:B9,B16:100n;"
            "D:D1:C16,GN16:1N4148;"
            "D:D2:GN17,C17:1N34A;"
            "W:W5:D16,D17:purple;"
            "R:R4:B17,B21:4.7k;"
            "P:P3:G21,G22,G23:50k:3,B;"
            "W:W6:E21,F21:blue;"
            "C:C3:H22,GNB22:22n;"
            "W:W8:D21,D25:yellow;"
            "W:W9:A26,GN26:black;"
            "P:P2:C26,C28,C25:100k:2,A;"
            "W:W10:B28,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 4: LPB-1 Linear Power Booster
        {
            "LPB-1 Power Booster (2N5088)",
            "LPB-1 Boost",
            "Electro-Harmonix style single-transistor common-emitter booster. Adds up to +25 dB of punchy analog grit.",
            {"Boost", "Aux 2", "Aux 3", "Aux 4"},
            {0.65f, 0.50f, 0.50f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B7:100n;"
            "R:R1:A7,VP7:430k;"
            "R:R2:D7,GN7:43k;"
            "Q:Q1:E9,E7,E8:2N5088;"
            "R:R3:A9,VP9:10k;"
            "R:R4:A8,GN8:390;"
            "C:C2:C9,C18:100n;"
            "W:W2:A19,GN19:black;"
            "P:P1:D19,D21,D18:100k:1,A;"
            "W:W3:C21,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 5: Op-Amp Soft Clipper (Tube Screamer style)
        {
            "Op-Amp Overdrive (TL072 + Diodes)",
            "Op-Amp OD",
            "Single-supply TL072 op-amp overdrive with anti-parallel 1N4148 feedback diodes and passive tone filter. Swap diodes for LEDs or Ge!",
            {"Drive", "Level", "Tone", "Aux 4"},
            {0.70f, 0.65f, 0.60f, 0.50f},
            "R:R1:A4,VP4:10k;"
            "R:R2:B4,GN4:10k;"
            "C:C0:C4,GN5:10u;"
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B8:100n;"
            "R:R3:D8,D4:470k;"
            "O:U1:E8,E12,E15:TL072;"
            "R:R4:F12,F10:4.7k;"
            "W:W2:E12,F12:blue;"
            "C:C2:G10,GNB10:1u;"
            "R:R5:C12,C13:10k;"
            "P:P1:B13,B14,B15:100k:1,A;"
            "W:W3:A14,A15:yellow;"
            "D:D1:D12,D15:1N4148;"
            "D:D2:A15,A12:1N4148;"
            "C:C3:C15,C20:1u;"
            "R:R6:B20,B23:2.2k;"
            "P:P3:G23,G24,G25:20k:3,B;"
            "W:W4:E23,F23:blue;"
            "C:C4:H24,GNB24:47n;"
            "W:W6:D23,D26:yellow;"
            "W:W7:A27,GN27:black;"
            "P:P2:C27,C29,C26:100k:2,A;"
            "W:W8:B29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 6: ProCo RAT Distortion (LM308 + Dual-Leg Gain + 1N914 Hard Clip + Classic Filter)
        {
            "ProCo RAT Distortion (LM308)",
            "ProCo RAT",
            "Iconic LM308 op-amp distortion with dual 47R/560R gain legs, 1N914 hard clipping to ground, and classic RAT Filter (clockwise = darker). Swap D1/D2 to LED_RED for Turbo RAT!",
            {"Distort", "Volume", "Filter", "Aux 4"},
            {0.75f, 0.70f, 0.35f, 0.50f},
            "R:R1:A4,VP4:100k;"
            "R:R2:B4,GN4:100k;"
            "C:C0:C4,GN5:4.7u;"
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "R:R8:B2,B5:1k;"
            "C:C1:C5,C7:22n;"
            "R:R3:D7,D4:1M;"
            "O:U1:E7,E11,E14:LM308;"
            "P:P1:B11,B12,B14:100k:1,A;"
            "W:W2:A12,A14:yellow;"
            "C:C6:C11,C14:100p;"
            "W:W3:D11,F11:blue;"
            "R:R4:G11,G9:47;"
            "C:C2:H9,GNB9:2.2u;"
            "R:R5:H11,H13:560;"
            "C:C3:I13,GNB13:4.7u;"
            "C:C4:D14,D17:4.7u;"
            "R:R6:C17,C19:1k;"
            "D:D1:B19,GN19:1N914;"
            "D:D2:GN20,B20:1N914;"
            "W:W4:A19,A20:purple;"
            "R:R7:D20,D22:1.5k;"
            "W:W5:E22,G22:blue;"
            "P:P3:F22,F24,F25:100k:3,A;"
            "W:W6:I24,I25:yellow;"
            "C:C5:H24,GNB24:3.3n;"
            "W:W7:G24,E26:yellow;"
            "W:W8:A27,GN27:black;"
            "P:P2:C27,C29,C26:100k:2,A;"
            "W:W9:B29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 7: Big Muff Pi (3-Stage Sustaining Fuzz + Iconic Mid-Scoop Tone Stack)
        {
            "Big Muff Pi (Fuzz + Scoop Tone)",
            "Big Muff Pi",
            "Wall-of-sound violin-sustain 2N5088 Muff fuzz with feedback diode clipping, iconic passive mid-scoop Tone stack (39k/3.9nF vs 22k/10nF), and recovery stage.",
            {"Sustain", "Volume", "Tone", "Aux 4"},
            {0.80f, 0.65f, 0.55f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B4:100n;"
            "W:W2:A5,GN5:black;"
            "P:P1:B5,B6,B4:100k:1,A;"
            "R:R1:C6,C8:10k;"
            "Q:Q1:E10,E8,E9:2N5088;"
            "R:R2:A10,VP10:10k;"
            "R:R3:B10,B8:470k;"
            "R:R4:D8,GN8:100k;"
            "R:R5:A9,GN9:150;"
            "C:C2:C10,C12:100n;"
            "R:R6:D12,D13:10k;"
            "Q:Q2:E15,E13,E14:2N5088;"
            "R:R7:A15,VP15:10k;"
            "R:R8:B15,B13:470k;"
            "R:R9:A14,GN14:100;"
            "W:W3:C13,F13:blue;"
            "W:W4:D15,F15:blue;"
            "C:C3:G15,G17:100n;"
            "D:D1:H17,H13:1N4148;"
            "D:D2:I13,I17:1N4148;"
            "C:C4:J15,J13:470p;"
            "C:C5:C15,C18:100n;"
            "C:C6:B18,B21:3.9n;"
            "R:R10:A21,GN21:39k;"
            "R:R11:D18,D19:22k;"
            "C:C7:A19,GN19:10n;"
            "P:P3:C19,C20,C21:100k:3,B;"
            "C:C8:D20,D23:100n;"
            "Q:Q3:E25,E23,E24:2N5088;"
            "R:R12:A23,VP23:470k;"
            "R:R13:B23,GN23:100k;"
            "R:R14:A25,VP25:10k;"
            "R:R15:A24,GN24:1.8k;"
            "C:C9:C25,C27:100n;"
            "W:W5:A28,GN28:black;"
            "P:P2:D28,D29,D27:100k:2,A;"
            "W:W6:C29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 8: Crybaby Inductor Wah (500mH Active RLC Miller-Sweep Wah)
        {
            "Crybaby Inductor Wah (500mH)",
            "Crybaby Wah",
            "Authentic active inductor wah using a 500mH coil and Miller-effect sweep capacitor. Map Pot 1 (Wah) to an expression pedal or MIDI CC in MODEP, or dial in a cocked-wah tone!",
            {"Wah", "Volume", "Q Res", "Aux 4"},
            {0.55f, 0.75f, 0.70f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "R:R1:B2,B5:22k;"
            "C:C1:C5,C8:10n;"
            "Q:Q1:E10,E8,E9:2N3904;"
            "R:R2:A10,VP10:22k;"
            "R:R3:A9,GN9:390;"
            "W:W2:C10,C13:yellow;"
            "Q:Q2:E15,E13,E14:2N3904;"
            "W:W3:A15,VP15:red;"
            "R:R4:A14,GN14:10k;"
            "W:W4:D14,F14:blue;"
            "L:L1:D8,F8:500m;"
            "R:R5:G14,G8:470k;"
            "R:R6:H8,GNB8:100k;"
            "C:C2:I8,GNB9:4.7u;"
            "R:R7:B8,B11:15k;"
            "P:P3:G10,G11,G12:100k:3,B;"
            "W:W5:C11,F11:blue;"
            "W:W6:H10,H8:purple;"
            "W:W7:H11,H12:yellow;"
            "W:W8:J14,J17:yellow;"
            "W:W9:J19,GNB19:black;"
            "P:P1:G17,G18,G19:100k:1,A;"
            "C:C3:A8,A18:10n;"
            "W:W10:B18,F18:orange;"
            "C:C4:B14,B23:220n;"
            "W:W11:A24,GN24:black;"
            "P:P2:D24,D26,D23:100k:2,A;"
            "W:W12:C26,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 9: Green Ringer Octave-Up (Phase Splitter + Full-Wave 1N34A Frequency Doubler)
        {
            "Green Ringer Octave-Up (1N34A)",
            "Octave-Up",
            "Classic Dan Armstrong analog octave-up doubler: 2N5088 phase splitter feeding a full-wave 1N34A Germanium rectifier with clean/octave Mix. Play high up the neck with neck pickup!",
            {"Drive", "Volume", "Oct Mix", "Aux 4"},
            {0.80f, 0.70f, 0.85f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "W:W2:A3,GN3:black;"
            "P:P1:B3,B4,B2:50k:1,A;"
            "C:C1:C4,C6:100n;"
            "Q:Q1:E8,E6,E7:2N5088;"
            "R:R1:A6,VP6:470k;"
            "R:R2:B6,GN6:100k;"
            "R:R3:A8,VP8:10k;"
            "R:R4:A7,GN7:1.5k;"
            "C:C3:C8,C12:100n;"
            "Q:Q2:E14,E12,E13:2N5088;"
            "R:R5:A12,VP12:470k;"
            "R:R6:B12,GN12:470k;"
            "R:R7:A14,VP14:10k;"
            "R:R8:A13,GN13:10k;"
            "C:C4:C14,C17:2.2u;"
            "R:R9:D17,GN17:22k;"
            "D:D1:B17,B20:1N34A;"
            "W:W3:D13,F13:blue;"
            "C:C5:G13,G16:2.2u;"
            "R:R12:G16,G17:10k;"
            "R:R10:H17,GNB17:22k;"
            "D:D2:I17,I20:1N34A;"
            "W:W4:E20,F20:purple;"
            "R:R11:A20,GN20:47k;"
            "C:C6:C20,GN21:1n;"
            "C:C7:D20,D24:100n;"
            "W:W5:J16,J22:yellow;"
            "W:W6:F22,E22:blue;"
            "P:P3:C22,C23,C24:100k:3,B;"
            "W:W7:B23,B26:yellow;"
            "W:W8:A27,GN27:black;"
            "P:P2:C27,C29,C26:100k:2,A;"
            "W:W9:B29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 10: Dallas Rangemaster Treble Booster (AC128 PNP Germanium)
        {
            "Dallas Rangemaster (AC128 Ge)",
            "Rangemaster",
            "Iconic 1960s PNP Germanium Treble Booster with continuous Range control (CCW = classic bright 4.7nF treble bite, CW = fat full-range Ge boost).",
            {"Boost", "Aux 2", "Range", "Aux 4"},
            {0.75f, 0.50f, 0.15f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B8:4.7n;"
            "C:C2:C2,C4:47n;"
            "P:P3:D4,D5,D8:50k:3,B;"
            "W:W2:A4,A5:yellow;"
            "Q:Q1:E10,E8,E9:AC128;"
            "R:R1:A8,VP8:68k;"
            "R:R2:D8,GN8:470k;"
            "R:R3:A9,VP9:1.8k;"
            "C:C3:B9,VP10:47u;"
            "R:R4:A10,GN10:10k;"
            "C:C4:C10,C18:10n;"
            "W:W3:A19,GN19:black;"
            "P:P1:D19,D21,D18:100k:1,A;"
            "W:W4:C21,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 11: 3-Band Amp Tone Stack + Preamp (Bass / Mid / Treble / Level)
        {
            "3-Band Amp Tone Stack (TMB)",
            "Amp Tone TMB",
            "Classic Fender/Marshall passive Bass-Mid-Treble tone stack with TL072 recovery preamp using all 4 knobs. Great for sculpting pedals or building an amp-in-a-box!",
            {"Bass", "Mid", "Treble", "Level"},
            {0.55f, 0.50f, 0.60f, 0.65f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "R:R3:B2,B6:33k;"
            "C:C1:C2,C12:470p;"
            "C:C2:C6,C9:22n;"
            "C:C3:D6,D10:22n;"
            "W:W2:E10,F10:blue;"
            "W:W3:J9,GNB9:black;"
            "P:P2:G9,G10,G11:25k:2,B;"
            "W:W4:H10,H11:yellow;"
            "P:P1:B10,B11,B9:250k:1,A;"
            "P:P3:D11,D13,D12:250k:3,B;"
            "C:C4:C13,C18:100n;"
            "R:R1:A20,VP20:10k;"
            "R:R2:B20,GN20:10k;"
            "C:C0:C20,GN21:10u;"
            "R:R4:D18,D20:1M;"
            "O:U1:E18,E22,E24:TL072;"
            "R:R5:B22,B24:47k;"
            "R:R6:F22,F20:6.8k;"
            "W:W5:D22,F22:blue;"
            "C:C5:G20,GNB20:2.2u;"
            "C:C6:C24,C26:1u;"
            "W:W6:A27,GN27:black;"
            "P:P4:D27,D29,D26:100k:4,A;"
            "W:W7:C29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 12: Fetzer Valve / 2-Stage JFET Overdrive (J201 + 2N5457)
        {
            "JFET Valve Overdrive (J201 + 2N5457)",
            "JFET Valve OD",
            "Warm 2-stage Tweed/Blackface-inspired JFET overdrive using J201 and 2N5457 transistors. Quadratic channel saturation and gate-junction grid compression yield lush tube-like 2nd-harmonic crunch.",
            {"Drive", "Volume", "Tone", "Aux 4"},
            {0.75f, 0.65f, 0.60f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:100n;"
            "R:R1:A6,GN6:1M;"
            "J:J1:E8,E6,E7:J201;"
            "R:R2:A8,VP8:12k;"
            "R:R3:A7,GN7:1k;"
            "C:C2:B7,GN8:22u;"
            "C:C3:C8,C11:100n;"
            "W:W2:A12,GN12:black;"
            "P:P1:B12,B13,B11:100k:1,A;"
            "R:R4:D13,D15:10k;"
            "R:R5:A15,GN15:1M;"
            "J:J2:E17,E15,E16:2N5457;"
            "R:R6:A17,VP17:5.6k;"
            "R:R7:A16,GN16:1k;"
            "C:C4:B16,GN17:10u;"
            "C:C5:C17,C21:100n;"
            "R:R8:B21,B23:4.7k;"
            "W:W3:E23,F23:blue;"
            "P:P3:G23,G24,G25:50k:3,B;"
            "C:C6:H24,GNB24:22n;"
            "W:W4:D23,D26:yellow;"
            "W:W5:A27,GN27:black;"
            "P:P2:C27,C29,C26:100k:2,A;"
            "W:W6:B29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 13: MOSFET Boost & Asymmetric Overdrive (BS170 SHO / OCD Style)
        {
            "MOSFET Boost / OD (BS170 SHO)",
            "MOSFET Boost",
            "High-impedance 5M-ohm BS170 MOSFET boost inspired by the Z.Vex SHO with Crackle/Gain source bypass plus a blendable diode-wired BS170 asymmetric MOSFET clipper (Bite).",
            {"Crackle", "Volume", "Bite", "Aux 4"},
            {0.75f, 0.55f, 0.65f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:100n;"
            "R:R1:A6,VP6:10M;"
            "R:R2:D6,GN6:10M;"
            "M:M1:E8,E6,E7:BS170;"
            "R:R3:A8,VP8:3.9k;"
            "R:R4:A7,GN7:1.5k;"
            "W:W2:E7,F7:blue;"
            "P:P1:G9,G8,G7:5k:1,C;"
            "C:C2:H8,GNB8:10u;"
            "C:C3:C8,C14:100n;"
            "R:R5:B14,B17:4.7k;"
            "W:W4:E17,F17:blue;"
            "P:P3:G19,G18,G17:10k:3,C;"
            "M:M2:I18,H18,I21:BS170;"
            "W:W5:J21,GNB21:black;"
            "W:W6:D17,D24:yellow;"
            "W:W7:A25,GN25:black;"
            "P:P2:C25,C27,C24:100k:2,A;"
            "W:W8:B27,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 14: Optical Vactrol Tremolo (J201 + OPTO_LFO + 2N5088)
        {
            "Optical Tremolo (Vactrol LFO)",
            "Opto Tremolo",
            "Classic Blackface/Demeter-style optical tremolo. A J201 high-Z preamp feeds an LFO-driven CdS Vactrol shunt cell with authentic asymmetric phosphor decay and 2N5088 makeup gain.",
            {"Rate", "Volume", "Depth", "Aux 4"},
            {0.45f, 0.70f, 0.85f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:100n;"
            "R:R1:A6,GN6:1M;"
            "J:J1:E8,E6,E7:J201;"
            "R:R2:A8,VP8:10k;"
            "R:R3:A7,GN7:1k;"
            "C:C2:C8,C12:100n;"
            "R:R4:B12,B15:22k;"
            "V:V1:D15,GN15:OPTO_LFO:1,3;"
            "C:C3:C15,C19:100n;"
            "R:R5:A19,VP19:470k;"
            "R:R6:B19,GN19:100k;"
            "Q:Q1:E21,E19,E20:2N5088;"
            "R:R7:A21,VP21:10k;"
            "R:R8:A20,GN20:1.8k;"
            "C:C4:C21,C25:100n;"
            "W:W2:A26,GN26:black;"
            "P:P2:D26,D28,D25:100k:2,A;"
            "W:W3:C28,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 15: Optical Feedback Compressor (4-Pin VTL5C1 + TL072)
        {
            "Optical Compressor (VTL5C1 Vactrol)",
            "Opto Comp",
            "True circuit-driven LA-2A/Diamond-style optical feedback compressor. A TL072 recovery amp drives the physical LED inside a 4-pin VTL5C1 Vactrol to smoothly clamp loud transients.",
            {"Comp", "Level", "Aux 3", "Aux 4"},
            {0.85f, 0.65f, 0.50f, 0.50f},
            "R:R_v1:A4,VP4:10k;"
            "R:R_v2:B4,GN4:10k;"
            "C:C0:C4,GN5:10u;"
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:100n;"
            "R:R1:C6,C8:15k;"
            "W:W2:E8,F8:blue;"
            "C:C2:D8,D11:100n;"
            "R:R2:A11,A4:1M;"
            "O:U1:E11,E14,E17:TL072;"
            "R:R3:B14,B17:47k;"
            "R:R4:C14,C12:4.7k;"
            "C:C3:D12,GN12:4.7u;"
            "C:C4:D17,D25:1u;"
            "W:W3:A26,GN26:black;"
            "P:P2:C26,C28,C25:100k:2,A;"
            "W:W4:B28,B30:green;"
            "X:OUT1:A30,GN30:OUT;"
            "W:W5:E17,F17:yellow;"
            "C:C5:G17,G19:2.2u;"
            "W:W6:J20,GNB20:black;"
            "P:P1:H20,H21,H19:10k:1,A;"
            "R:R5:G21,G23:220;"
            "D:D1:GNB23,I23:1N4148;"
            "V:V1:G8,GNB8,H23,GNB23:VTL5C1"
        },

        // 16: Klon Centaur (Dual-Path Clean Blend + 1N34A Ge Hard Clip + Treble)
        {
            "Klon Centaur (Dual-Path Ge Overdrive)",
            "Klon Centaur",
            "Legendary transparent overdrive with true dual-gang Gain control (P1A + P1B) blending a sparkling clean boost path with a mid-focused TL072 + 1N34A Germanium hard-clipped path into an inverting TL072 summing amp and Treble control.",
            {"Gain", "Output", "Treble", "Aux 4"},
            {0.65f, 0.65f, 0.60f, 0.50f},
            "R:R_v1:A4,VP4:10k;"
            "R:R_v2:B4,GN4:10k;"
            "C:C0:C4,GN5:10u;"
            "W:W_vr:E4,F4:red;"
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B7:100n;"
            "R:R1:D7,D4:100k;"
            "O:U1:E7,E10,E12:TL072;"
            "P:P1B:B10,B11,B12:100k:1,B;"
            "W:W2:A11,A12:yellow;"
            "C:C9:A10,D12:390p;"
            "R:R2:C10,C9:4.7k;"
            "C:C2:D9,GN9:100n;"
            "C:C3:C12,C14:1u;"
            "R:R3:D14,D15:1k;"
            "D:D1:B15,GN15:1N34A;"
            "D:D2:GN16,B16:1N34A;"
            "W:W3:C15,C16:purple;"
            "C:C5:D16,D19:1u;"
            "R:R4:C19,C22:15k;"
            "W:W5:C7,F7:blue;"
            "C:C4:G7,G9:100n;"
            "P:P1A:H9,H10,H11:100k:1,B;"
            "W:W6:J11,GNB11:black;"
            "C:C8:I10,I19:1u;"
            "R:R5:H19,H22:22k;"
            "W:W7:F22,D22:blue;"
            "W:W9:G4,G21:red;"
            "W:W10:F21,D21:red;"
            "O:U2:E21,E22,E24:TL072;"
            "R:R7:B22,B24:47k;"
            "C:C7:C24,C25:1u;"
            "R:R8:D25,D26:6.8k;"
            "W:W11:E26,F26:blue;"
            "P:P3:G26,G27,G28:25k:3,B;"
            "C:C6:H27,GNB27:18n;"
            "W:W13:A27,GN27:black;"
            "P:P2:B27,B29,B26:100k:2,A;"
            "W:W14:C29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 17: Marshall Bluesbreaker Mk1 (Twin TL072 + 4-Diode Series-Paired Soft Clip)
        {
            "Marshall Bluesbreaker (4-Diode OD)",
            "Bluesbreaker",
            "Classic Mk1 Bluesbreaker transparent overdrive. Two cascaded TL072 gain stages with four series-paired 1N4148 soft-clipping diodes in the feedback loop for doubled JTM45-style dynamic headroom and sparkle.",
            {"Gain", "Volume", "Tone", "Aux 4"},
            {0.70f, 0.65f, 0.60f, 0.50f},
            "R:R_v1:A4,VP4:10k;"
            "R:R_v2:B4,GN4:10k;"
            "C:C0:C4,GN5:10u;"
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,A2:orange;"
            "C:C1:B2,B6:10n;"
            "R:R1:D6,D4:1M;"
            "O:U1:E6,E8,E10:TL072;"
            "R:R2:B8,B10:22k;"
            "R:R3:C8,C7:10k;"
            "C:C2:D7,GN7:100n;"
            "R:R4:D10,D12:10k;"
            "O:U2:E12,E14,E19:TL072;"
            "R:R5:C14,C13:3.3k;"
            "C:C3:D13,GN13:100n;"
            "R:R6:A14,A15:10k;"
            "P:P1:B15,B17,B19:100k:1,A;"
            "W:W2:A17,A19:yellow;"
            "W:W3:D14,F14:blue;"
            "W:W4:D19,F19:blue;"
            "D:D1:G14,G16:1N4148;"
            "D:D2:H16,H19:1N4148;"
            "D:D3:I19,I17:1N4148;"
            "D:D4:J17,J14:1N4148;"
            "C:C4:H14,G19:100p;"
            "C:C5:C19,C21:100n;"
            "R:R7:B21,B23:10k;"
            "W:W5:E23,F23:blue;"
            "P:P3:G23,G24,G25:25k:3,B;"
            "C:C6:H24,GNB24:22n;"
            "W:W6:D23,D26:yellow;"
            "W:W7:A27,GN27:black;"
            "P:P2:C27,C29,C26:100k:2,A;"
            "W:W8:B29,B30:green;"
            "X:OUT1:A30,GN30:OUT"
        },

        // 18: Blank Breadboard (Bypass Jumper)
        {
            "Blank Breadboard (Bypass Wire)",
            "Blank Board",
            "Clean IN-to-OUT jumper wire on an empty breadboard. Ready to prototype your own guitar effect from scratch!",
            {"Pot 1", "Pot 2", "Pot 3", "Pot 4"},
            {0.50f, 0.50f, 0.50f, 0.50f},
            "X:IN1:A1,GN1:IN;"
            "W:W1:B1,B30:orange;"
            "X:OUT1:A30,GN30:OUT"
        }
    };
    return kPresets;
}

} // namespace breadboard
