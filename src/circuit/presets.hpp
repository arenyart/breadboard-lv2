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

constexpr size_t kNumPresets = 8;

inline const BreadboardPreset* getPresets() {
    static const BreadboardPreset kPresets[kNumPresets] = {
        // 0: Bazz Fuss
        {
            "Bazz Fuss (1-Transistor Fuzz)",
            "Bazz Fuss",
            "Minimalist single-transistor silicon fuzz with collector-to-base feedback diode. Thick, gated square-wave sustain.",
            {"Drive", "Volume", "Aux 3", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "W:W1:IN,A2:orange;"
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
            "W:W5:C21,OUT:green"
        },

        // 1: Silicon Fuzz Face
        {
            "Silicon Fuzz Face (BC108)",
            "Si Fuzz Face",
            "Classic 2-transistor direct-coupled NPN silicon Fuzz Face with reverse-log Fuzz emitter bypass and Bias control.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.55f, 0.50f, 0.50f},
            "W:W1:IN,A2:orange;"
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
            "W:W8:C25,OUT:green"
        },

        // 2: Germanium Fuzz Face
        {
            "Germanium Fuzz Face (AC128 PNP)",
            "Ge Fuzz Face",
            "Warm vintage 2-transistor PNP Germanium Fuzz Face with soft Ge knees and realistic collector-base leakage. Cleans up smoothly with Input Trim.",
            {"Fuzz", "Volume", "Bias", "Aux 4"},
            {0.85f, 0.60f, 0.50f, 0.50f},
            "W:W1:IN,A2:orange;"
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
            "W:W8:C25,OUT:green"
        },

        // 3: Electra Distortion
        {
            "Electra Distortion (Asym Diodes)",
            "Electra Dist",
            "Classic 2N3904 single-transistor overdrive feeding asymmetric 1N4148 + 1N34A clipping diodes and passive tone stack.",
            {"Drive", "Volume", "Tone", "Aux 4"},
            {0.75f, 0.65f, 0.60f, 0.50f},
            "W:W1:IN,A2:orange;"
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
            "W:W10:B28,OUT:green"
        },

        // 4: LPB-1 Linear Power Booster
        {
            "LPB-1 Power Booster (2N5088)",
            "LPB-1 Boost",
            "Electro-Harmonix style single-transistor common-emitter booster. Adds up to +25 dB of punchy analog grit.",
            {"Boost", "Aux 2", "Aux 3", "Aux 4"},
            {0.65f, 0.50f, 0.50f, 0.50f},
            "W:W1:IN,A2:orange;"
            "C:C1:B2,B7:100n;"
            "R:R1:A7,VP7:430k;"
            "R:R2:D7,GN7:43k;"
            "Q:Q1:E9,E7,E8:2N5088;"
            "R:R3:A9,VP9:10k;"
            "R:R4:A8,GN8:390;"
            "C:C2:C9,C18:100n;"
            "W:W2:A19,GN19:black;"
            "P:P1:D19,D21,D18:100k:1,A;"
            "W:W3:C21,OUT:green"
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
            "W:W1:IN,A2:orange;"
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
            "W:W8:B29,OUT:green"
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
            "W:W1:IN,A2:orange;"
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
            "W:W9:B29,OUT:green"
        },

        // 7: Blank Breadboard (Bypass Jumper)
        {
            "Blank Breadboard (Bypass Wire)",
            "Blank Board",
            "Clean IN-to-OUT jumper wire on an empty breadboard. Ready to prototype your own guitar effect from scratch!",
            {"Pot 1", "Pot 2", "Pot 3", "Pot 4"},
            {0.50f, 0.50f, 0.50f, 0.50f},
            "W:W1:IN,A2:orange;"
            "W:W2:B2,OUT:green"
        }
    };
    return kPresets;
}

} // namespace breadboard
