function (event, funcs) {
    const CIRCUIT_URI = "https://github.com/breadboard-lv2/breadboard#circuit";
    const SVG_NS = "http://www.w3.org/2000/svg";

    const PRESETS = [
        {
            name: "Bazz Fuss",
            pots: ["DRIVE", "VOL", "POT 3", "POT 4"],
            defaults: [0.85, 0.55, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;W:W2:J3,GN3:black;P:P1:I3,I4,I2:50k:1,A;C:C1:H4,H9:4.7u;Q:Q1:F11,F9,F10:2N5088;W:W3:J10,GN10:black;D:D1:I11,I9:1N914;R:R1:J11,VP11:10k;C:C2:H11,H18:100n;W:W4:J19,GN19:black;P:P2:G19,G21,G18:100k:2,A;W:W5:H21,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Si Fuzz Face",
            pots: ["FUZZ", "VOL", "BIAS", "POT 4"],
            defaults: [0.85, 0.55, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:2.2u;Q:Q1:F8,F6,F7:BC108;W:W2:J7,GN7:black;R:R1:J8,VP8:33k;W:W3:H8,H12:yellow;Q:Q2:F14,F12,F13:BC108;R:R4:G13,G6:100k;W:W4:E13,F13:blue;W:W5:A11,GNB11:black;P:P1:D11,D12,D13:1k:1,C;C:C2:C12,GNB12:22u;R:R2:J14,J16:2.2k;P:P3:I16,I17,I18:10k:3,B;W:W6:J17,VP17:red;C:C3:H14,H22:22n;W:W7:J23,GN23:black;P:P2:G23,G25,G22:100k:2,A;W:W8:H25,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Ge Fuzz Face",
            pots: ["FUZZ", "VOL", "BIAS", "POT 4"],
            defaults: [0.85, 0.60, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:2.2u;Q:Q1:F8,F6,F7:AC128;W:W2:J7,VP7:red;R:R1:J8,GN8:33k;W:W3:H8,H12:yellow;Q:Q2:F14,F12,F13:AC128;R:R4:G13,G6:100k;W:W4:E13,F13:blue;W:W5:A11,VPB11:red;P:P1:D11,D12,D13:1k:1,C;C:C2:C12,VPB12:22u;R:R2:J14,J16:2.2k;P:P3:I16,I17,I18:10k:3,B;W:W6:J17,GN17:black;C:C3:H14,H22:47n;W:W7:J23,GN23:black;P:P2:G23,G25,G22:100k:2,A;W:W8:H25,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Electra Dist",
            pots: ["DRIVE", "VOL", "TONE", "POT 4"],
            defaults: [0.75, 0.65, 0.60, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I7:100n;Q:Q1:F9,F7,F8:2N3904;R:R1:H9,H7:2.2M;R:R2:J9,VP9:10k;R:R3:E8,GNB8:470;W:W2:F8,E8:blue;P:P1:D9,D10,D11:1k:1,C;W:W3:C8,C11:yellow;C:C4:C10,GNB10:10u;C:C2:I9,I16:100n;D:D1:H16,GN16:1N4148;D:D2:GN17,H17:1N34A;W:W5:G16,G17:purple;R:R4:I17,I21:4.7k;P:P3:D21,D22,D23:50k:3,B;W:W6:F21,E21:blue;C:C3:C22,GNB22:22n;W:W8:G21,G25:yellow;W:W9:J26,GN26:black;P:P2:H26,H28,H25:100k:2,A;W:W10:I28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "LPB-1 Boost",
            pots: ["BOOST", "POT 2", "POT 3", "POT 4"],
            defaults: [0.65, 0.50, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I7:100n;R:R1:J7,VP7:430k;R:R2:G7,GN7:43k;Q:Q1:F9,F7,F8:2N5088;R:R3:J9,VP9:10k;R:R4:J8,GN8:390;C:C2:H9,H18:100n;W:W2:J19,GN19:black;P:P1:G19,G21,G18:100k:1,A;W:W3:H21,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Op-Amp OD",
            pots: ["DRIVE", "LEVEL", "TONE", "POT 4"],
            defaults: [0.70, 0.65, 0.60, 0.50],
            dsl: "R:R1:J4,VP4:10k;R:R2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I8:100n;R:R3:G8,G4:470k;O:U1:F8,F12,F15:TL072;R:R4:E12,E10:4.7k;W:W2:F12,E12:blue;C:C2:D10,GNB10:1u;R:R5:H12,H13:10k;P:P1:I13,I14,I15:100k:1,A;W:W3:J14,J15:yellow;D:D1:G12,G15:1N4148;D:D2:J15,J12:1N4148;C:C3:H15,H20:1u;R:R6:I20,I23:2.2k;P:P3:D23,D24,D25:20k:3,B;W:W4:F23,E23:blue;C:C4:C24,GNB24:47n;W:W6:G23,G26:yellow;W:W7:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W8:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "ProCo RAT",
            pots: ["DISTORT", "VOL", "FILTER", "POT 4"],
            defaults: [0.75, 0.70, 0.35, 0.50],
            dsl: "R:R1:J4,VP4:100k;R:R2:I4,GN4:100k;C:C0:H4,GN5:4.7u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;R:R8:I2,I5:1k;C:C1:H5,H7:22n;R:R3:G7,G4:1M;O:U1:F7,F11,F14:LM308;P:P1:I11,I12,I14:100k:1,A;W:W2:J12,J14:yellow;C:C6:H11,H14:100p;W:W3:G11,E11:blue;R:R4:D11,D9:47;C:C2:C9,GNB9:2.2u;R:R5:C11,C13:560;C:C3:B13,GNB13:4.7u;C:C4:G14,G17:4.7u;R:R6:H17,H19:1k;D:D1:I19,GN19:1N914;D:D2:GN20,I20:1N914;W:W4:J19,J20:purple;R:R7:G20,G22:1.5k;W:W5:F22,D22:blue;P:P3:E22,E24,E25:100k:3,A;W:W6:B24,B25:yellow;C:C5:C24,GNB24:3.3n;W:W7:D24,F26:yellow;W:W8:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W9:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Big Muff Pi",
            pots: ["SUSTAIN", "VOL", "TONE", "POT 4"],
            defaults: [0.80, 0.65, 0.55, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I4:100n;W:W2:J5,GN5:black;P:P1:I5,I6,I4:100k:1,A;R:R1:H6,H8:10k;Q:Q1:F10,F8,F9:2N5088;R:R2:J10,VP10:10k;R:R3:I10,I8:470k;R:R4:G8,GN8:100k;R:R5:J9,GN9:150;C:C2:H10,H12:100n;R:R6:G12,G13:10k;Q:Q2:F15,F13,F14:2N5088;R:R7:J15,VP15:10k;R:R8:I15,I13:470k;R:R9:J14,GN14:100;W:W3:H13,E13:blue;W:W4:G15,E15:blue;C:C3:D15,D17:100n;D:D1:C17,C13:1N4148;D:D2:B13,B17:1N4148;C:C4:A15,A13:470p;C:C5:H15,H18:100n;C:C6:I18,I21:3.9n;R:R10:J21,GN21:39k;R:R11:G18,G19:22k;C:C7:J19,GN19:10n;P:P3:H19,H20,H21:100k:3,B;C:C8:G20,G23:100n;Q:Q3:F25,F23,F24:2N5088;R:R12:J23,VP23:470k;R:R13:I23,GN23:100k;R:R14:J25,VP25:10k;R:R15:J24,GN24:1.8k;C:C9:H25,H27:100n;W:W5:J28,GN28:black;P:P2:G28,G29,G27:100k:2,A;W:W6:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Crybaby Wah",
            pots: ["WAH", "VOL", "Q RES", "POT 4"],
            defaults: [0.55, 0.75, 0.70, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;R:R1:I2,I5:22k;C:C1:H5,H8:10n;Q:Q1:F10,F8,F9:2N3904;R:R2:J10,VP10:22k;R:R3:J9,GN9:390;W:W2:H10,H13:yellow;Q:Q2:F15,F13,F14:2N3904;W:W3:J15,VP15:red;R:R4:J14,GN14:10k;W:W4:G14,E14:blue;L:L1:G8,E8:500m;R:R5:D14,D8:470k;R:R6:C8,GNB8:100k;C:C2:B8,GNB9:4.7u;R:R7:I8,I11:15k;P:P3:D10,D11,D12:100k:3,B;W:W5:H11,E11:blue;W:W6:C10,C8:purple;W:W7:C11,C12:yellow;W:W8:A14,A17:yellow;W:W9:A19,GNB19:black;P:P1:D17,D18,D19:100k:1,A;C:C3:J8,J18:10n;W:W10:I18,E18:orange;C:C4:I14,I23:220n;W:W11:J24,GN24:black;P:P2:G24,G26,G23:100k:2,A;W:W12:H26,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Octave-Up",
            pots: ["DRIVE", "VOL", "OCT MIX", "POT 4"],
            defaults: [0.80, 0.70, 0.85, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;W:W2:J3,GN3:black;P:P1:I3,I4,I2:50k:1,A;C:C1:H4,H6:100n;Q:Q1:F8,F6,F7:2N5088;R:R1:J6,VP6:470k;R:R2:I6,GN6:100k;R:R3:J8,VP8:10k;R:R4:J7,GN7:1.5k;C:C3:H8,H12:100n;Q:Q2:F14,F12,F13:2N5088;R:R5:J12,VP12:470k;R:R6:I12,GN12:470k;R:R7:J14,VP14:10k;R:R8:J13,GN13:10k;C:C4:H14,H17:2.2u;R:R9:G17,GN17:22k;D:D1:I17,I20:1N34A;W:W3:G13,E13:blue;C:C5:D13,D16:2.2u;R:R12:D16,D17:10k;R:R10:C17,GNB17:22k;D:D2:B17,B20:1N34A;W:W4:F20,E20:purple;R:R11:J20,GN20:47k;C:C6:H20,GN21:1n;C:C7:G20,G24:100n;W:W5:A16,A22:yellow;W:W6:E22,F22:blue;P:P3:H22,H23,H24:100k:3,B;W:W7:I23,I26:yellow;W:W8:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W9:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Rangemaster",
            pots: ["BOOST", "POT 2", "RANGE", "POT 4"],
            defaults: [0.75, 0.50, 0.15, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I8:4.7n;C:C2:H2,H4:47n;P:P3:G4,G5,G8:50k:3,B;W:W2:J4,J5:yellow;Q:Q1:F10,F8,F9:AC128;R:R1:J8,VP8:68k;R:R2:G8,GN8:470k;R:R3:J9,VP9:1.8k;C:C3:I9,VP10:47u;R:R4:J10,GN10:10k;C:C4:H10,H18:10n;W:W3:J19,GN19:black;P:P1:G19,G21,G18:100k:1,A;W:W4:H21,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Amp Tone TMB",
            pots: ["BASS", "MID", "TREBLE", "LEVEL"],
            defaults: [0.55, 0.50, 0.60, 0.65],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;R:R3:I2,I6:33k;C:C1:H2,H12:470p;C:C2:H6,H9:22n;C:C3:G6,G10:22n;W:W2:F10,E10:blue;W:W3:A9,GNB9:black;P:P2:D9,D10,D11:25k:2,B;W:W4:C10,C11:yellow;P:P1:I10,I11,I9:250k:1,A;P:P3:G11,G13,G12:250k:3,B;C:C4:H13,H18:100n;R:R1:J20,VP20:10k;R:R2:I20,GN20:10k;C:C0:H20,GN21:10u;R:R4:G18,G20:1M;O:U1:F18,F22,F24:TL072;R:R5:I22,I24:47k;R:R6:E22,E20:6.8k;W:W5:G22,E22:blue;C:C5:D20,GNB20:2.2u;C:C6:H24,H26:1u;W:W6:J27,GN27:black;P:P4:G27,G29,G26:100k:4,A;W:W7:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "JFET Valve OD",
            pots: ["DRIVE", "VOL", "TONE", "POT 4"],
            defaults: [0.75, 0.65, 0.60, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:J6,GN6:1M;J:J1:F8,F6,F7:J201;R:R2:J8,VP8:12k;R:R3:J7,GN7:1k;C:C2:I7,GN8:22u;C:C3:H8,H11:100n;W:W2:J12,GN12:black;P:P1:I12,I13,I11:100k:1,A;R:R4:G13,G15:10k;R:R5:J15,GN15:1M;J:J2:F17,F15,F16:2N5457;R:R6:J17,VP17:5.6k;R:R7:J16,GN16:1k;C:C4:I16,GN17:10u;C:C5:H17,H21:100n;R:R8:I21,I23:4.7k;W:W3:F23,E23:blue;P:P3:D23,D24,D25:50k:3,B;C:C6:C24,GNB24:22n;W:W4:G23,G26:yellow;W:W5:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W6:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "MOSFET Boost",
            pots: ["CRACKLE", "VOL", "BITE", "POT 4"],
            defaults: [0.75, 0.55, 0.65, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:J6,VP6:10M;R:R2:G6,GN6:10M;M:M1:F8,F6,F7:BS170;R:R3:J8,VP8:3.9k;R:R4:J7,GN7:1.5k;W:W2:F7,E7:blue;P:P1:D9,D8,D7:5k:1,C;C:C2:C8,GNB8:10u;C:C3:H8,H14:100n;R:R5:I14,I17:4.7k;W:W4:F17,E17:blue;P:P3:D19,D18,D17:10k:3,C;M:M2:B18,C18,B21:BS170;W:W5:A21,GNB21:black;W:W6:G17,G24:yellow;W:W7:J25,GN25:black;P:P2:H25,H27,H24:100k:2,A;W:W8:I27,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Opto Tremolo",
            pots: ["RATE", "VOL", "DEPTH", "POT 4"],
            defaults: [0.45, 0.70, 0.85, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:J6,GN6:1M;J:J1:F8,F6,F7:J201;R:R2:J8,VP8:10k;R:R3:J7,GN7:1k;C:C2:H8,H12:100n;R:R4:I12,I15:22k;V:V1:G15,GN15:OPTO_LFO:1,3;C:C3:H15,H19:100n;R:R5:J19,VP19:470k;R:R6:I19,GN19:100k;Q:Q1:F21,F19,F20:2N5088;R:R7:J21,VP21:10k;R:R8:J20,GN20:1.8k;C:C4:H21,H25:100n;W:W2:J26,GN26:black;P:P2:G26,G28,G25:100k:2,A;W:W3:H28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Opto Comp",
            pots: ["COMP", "LEVEL", "POT 3", "POT 4"],
            defaults: [0.85, 0.65, 0.50, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:H6,H8:15k;W:W2:F8,E8:blue;C:C2:G8,G11:100n;R:R2:J11,J4:1M;O:U1:F11,F14,F17:TL072;R:R3:I14,I17:47k;R:R4:H14,H12:4.7k;C:C3:G12,GN12:4.7u;C:C4:G17,G25:1u;W:W3:J26,GN26:black;P:P2:H26,H28,H25:100k:2,A;W:W4:I28,I30:green;X:OUT1:J30,GN30:OUT;W:W5:F17,E17:yellow;C:C5:D17,D19:2.2u;W:W6:A20,GNB20:black;P:P1:C20,C21,C19:10k:1,A;R:R5:D21,D23:220;D:D1:GNB23,B23:1N4148;V:V1:D8,GNB8,C23,GNB23:VTL5C1"
        },
        {
            name: "Klon Centaur",
            pots: ["GAIN", "OUTPUT", "TREBLE", "POT 4"],
            defaults: [0.65, 0.65, 0.60, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;W:W_vr:F4,E4:red;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I7:100n;R:R1:G7,G4:100k;O:U1:F7,F10,F12:TL072;P:P1B:I10,I11,I12:100k:1,B;W:W2:J11,J12:yellow;C:C9:J10,G12:390p;R:R2:H10,H9:4.7k;C:C2:G9,GN9:100n;C:C3:H12,H14:1u;R:R3:G14,G15:1k;D:D1:I15,GN15:1N34A;D:D2:GN16,I16:1N34A;W:W3:H15,H16:purple;C:C5:G16,G19:1u;R:R4:H19,H22:15k;W:W5:H7,E7:blue;C:C4:D7,D9:100n;P:P1A:C9,C10,C11:100k:1,B;W:W6:A11,GNB11:black;C:C8:B10,B19:1u;R:R5:C19,C22:22k;W:W7:E22,G22:blue;W:W9:D4,D21:red;W:W10:E21,G21:red;O:U2:F21,F22,F24:TL072;R:R7:I22,I24:47k;C:C7:H24,H25:1u;R:R8:G25,G26:6.8k;W:W11:F26,E26:blue;P:P3:D26,D27,D28:25k:3,B;C:C6:C27,GNB27:18n;W:W13:J27,GN27:black;P:P2:I27,I29,I26:100k:2,A;W:W14:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Bluesbreaker",
            pots: ["GAIN", "VOL", "TONE", "POT 4"],
            defaults: [0.70, 0.65, 0.60, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:10n;R:R1:G6,G4:1M;O:U1:F6,F8,F10:TL072;R:R2:I8,I10:22k;R:R3:H8,H7:10k;C:C2:G7,GN7:100n;R:R4:G10,G12:10k;O:U2:F12,F14,F19:TL072;R:R5:H14,H13:3.3k;C:C3:G13,GN13:100n;R:R6:J14,J15:10k;P:P1:I15,I17,I19:100k:1,A;W:W2:J17,J19:yellow;W:W3:G14,E14:blue;W:W4:G19,E19:blue;D:D1:D14,D16:1N4148;D:D2:C16,C19:1N4148;D:D3:B19,B17:1N4148;D:D4:A17,A14:1N4148;C:C4:C14,D19:100p;C:C5:H19,H21:100n;R:R7:I21,I23:10k;W:W5:F23,E23:blue;P:P3:D23,D24,D25:25k:3,B;C:C6:C24,GNB24:22n;W:W6:G23,G26:yellow;W:W7:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W8:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Tube Screamer",
            pots: ["DRIVE", "LEVEL", "TONE", "POT 4"],
            defaults: [0.70, 0.65, 0.55, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I7:22n;R:R1:G7,G4:510k;O:U1:F7,F10,F13:JRC4558;W:W2:I10,E10:blue;W:W4:H13,E13:blue;C:C3:D10,D13:51p;R:R2:C10,C8:4.7k;C:C2:B8,GNB8:47n;R:R3:H10,H11:15k;P:P1:I11,I12,I13:500k:1,A;W:W3:J12,J13:yellow;D:D1:G10,G13:1N4148;D:D2:J13,J10:1N4148;R:R4:C13,C16:1k;C:C4:B16,GNB16:220n;W:W5:E16,F16:yellow;R:R5:H16,H19:10k;O:U2:F19,F21,F24:JRC4558;W:W6:G19,E19:blue;W:W7:G21,E21:blue;P:P3:D19,D20,D21:20k:3,B;R:R7:C20,C18:220;C:C5:B18,GNB18:220n;R:R8:I21,I24:1k;C:C6:H24,H26:1u;W:W8:J27,GN27:black;P:P2:G27,G29,G26:100k:2,A;W:W9:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Percolator",
            pots: ["HARM", "BAL", "POT 3", "CLIP SW"],
            defaults: [0.80, 0.65, 0.50, 0.20],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;W:W2:J3,GN3:black;P:P1:I3,I4,I2:50k:1,A;C:C1:H4,H7:100n;Q:Q1:F9,F7,F8:AC128;R:R3:J8,VP8:4.7k;R:R2:J7,VP7:22k;W:W3:H9,H12:yellow;R:R4:G12,GN12:10k;Q:Q2:F14,F12,F13:2N3904;R:R5:J14,VP14:3.3k;R:R6:J13,GN13:1.5k;W:W4:G13,E13:blue;C:C2:D13,GNB13:4.7u;W:W5:G7,E7:blue;R:R1:C13,C7:100k;C:C3:H14,H17:100n;R:R7:I17,I20:1k;S:S1:H20,H21,H22:A:4;D:D1:J21,GN21:1N34A;D:D2:GN22,I21:1N34A;W:W6:G20,G25:yellow;W:W7:J26,GN26:black;P:P2:H26,H28,H25:100k:2,A;W:W8:I28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Tone Bender",
            pots: ["ATTACK", "LEVEL", "BIAS", "POT 4"],
            defaults: [0.85, 0.65, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I5:4.7u;Q:Q1:F7,F5,F6:AC128;W:W2:J6,VP6:red;R:R1:H7,H5:100k;R:R2:J7,GN7:10k;C:C2:I7,I10:10n;W:W3:J11,GN11:black;P:P1:H11,H12,H10:100k:1,A;C:C2b:I12,I13:100n;Q:Q2:F15,F13,F14:AC128;W:W5:J14,VP14:red;R:R3:J15,GN15:47k;W:W6:H15,H17:yellow;Q:Q3:F19,F17,F18:AC128;R:R4:G18,G13:100k;R:R5:J18,VP18:470;W:W7:I18,E18:blue;C:C3:D18,VPB18:22u;R:R6:J19,J21:2.2k;P:P3:I21,I22,I23:10k:3,B;W:W8:J22,GN22:black;C:C4:H19,H25:22n;W:W9:J26,GN26:black;P:P2:G26,G28,G25:100k:2,A;W:W10:H28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Power Boost",
            pots: ["GAIN", "VOL", "BASS", "TREBLE"],
            defaults: [0.70, 0.65, 0.55, 0.55],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I5:100n;Q:Q1:F7,F5,F6:BC108;R:R1:J5,VP5:100k;R:R2:H5,GN5:47k;R:R3:J7,VP7:8.2k;R:R4:J6,GN6:2.7k;W:W2:H7,H9:yellow;Q:Q2:F11,F9,F10:BC108;R:R5:J11,VP11:3.9k;R:R6:J10,GN10:1.5k;W:W3:G10,E10:blue;P:P1:D8,D9,D10:10k:1,C;C:C2:C9,GNB9:22u;C:C3:H11,H13:1u;R:R7:I13,I15:10k;P:P3:G17,G16,G15:100k:3,B;C:C4:J15,J16:47n;C:C5:I16,I17:47n;R:R8:H17,H23:10k;R:R9:H16,H20:10k;W:W5:G13,E13:blue;C:C7:D13,D15:2.2n;P:P4:C17,C16,C15:100k:4,B;C:C8:D17,D23:2.2n;W:W6:B16,B20:purple;W:W7:E20,G20:blue;W:W8:E23,G23:blue;Q:Q3:F22,F20,F21:BC108;R:R10:J22,VP22:4.7k;R:R11:J21,GN21:100;R:R12:I22,I20:220k;C:C6:H22,H23:2.2u;C:C9:I23,I25:1u;W:W9:J26,GN26:black;P:P2:G26,G28,G25:100k:2,A;W:W10:H28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Uni-Vibe",
            pots: ["SPEED", "VOL", "INTENS", "CH/VIB"],
            defaults: [0.45, 0.70, 0.85, 0.25],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;W:W_vr1:F4,E4:red;W:W_vr2:D4,D9:red;W:W_vr3:C9,C17:red;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:G6,G4:470k;O:U1:F8,F10,F12:TL072;R:R2:J6,J10:10k;R:R3:I10,I12:10k;C:C2:H6,H8:15n;W:W2:G8,E8:blue;V:V1:D8,D9:OPTO_LFO:1,3;O:U2:F16,F18,F20:TL072;R:R4:J12,J18:10k;R:R5:I18,I20:10k;C:C3:H12,H16:68n;W:W3:G16,E16:blue;V:V2:D16,D17:OPTO_LFO:1,3;W:W4:F6,E6:blue;C:C5:D6,D22:1u;W:W5:E22,G22:blue;S:S1:H22,H23,H24:A:4;R:R7:I23,I26:15k;C:C4:G20,G25:1u;R:R6:H25,H26:15k;W:W6:J27,GN27:black;P:P2:G27,G29,G26:100k:2,A;W:W7:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Auto-Wah",
            pots: ["SENS", "VOL", "PEAK", "POT 4"],
            defaults: [0.75, 0.70, 0.75, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;W:W_vr1:F4,E4:red;W:W_vr2:D4,D9:red;W:W_vr3:C9,C16:red;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I5:100n;R:R1:G5,G4:1M;R:R2:I5,I8:22k;R:R3:J8,J4:100k;O:U1:F10,F12,F14:TL072;W:W2:H10,H4:red;C:C2:H8,H12:10n;C:C3:G8,G14:10n;W:W3:F12,E12:blue;W:W4:F14,E14:blue;R:R4:D12,D13:47k;P:P3:C13,C15,C14:200k:3,B;W:W_q:B15,B14:yellow;W:W5:F8,E8:blue;W:W6:F5,E5:blue;C:C4:C5,C17:100n;W:W7:E17,G17:blue;W:W8:E16,G16:red;R:R5:H17,H16:470k;O:U2:F17,F19,F21:TL072;R:R6:I19,I18:2.2k;C:C5:H18,GN18:4.7u;R:R7:J19,J20:10k;P:P1:I20,I22,I21:100k:1,A;W:W9:J22,J21:yellow;C:C6:G21,G23:2.2u;D:D1:GN23,H23:1N4148;D:D2:I23,I24:1N4148;C:C7:H24,GN24:1u;R:R8:G24,GN25:47k;W:W10:F24,E24:purple;R:R9:D24,D22:180;V:V1:D8,D9,C22,GNB22:VTL5C1;C:C8:H14,H26:1u;W:W11:J27,GN27:black;P:P2:G27,G29,G26:100k:2,A;W:W12:H29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "PT2399 Delay",
            pots: ["TIME", "MIX", "REPEATS", "TONE"],
            defaults: [0.40, 0.50, 0.55, 0.60],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I5:100n;R:R1:H5,H7:12k;B:B1:F7,F13:PT2399:1;C:C2:H13,H16:1u;R:R_t:I16,I18:1k;W:W2:G18,E18:blue;P:P4:D18,D19,D20:25k:4,B;C:C3:C19,GNB19:22n;W:W3:J21,GN21:black;P:P3:H21,H22,H18:10k:3,B;R:R2:I22,I7:4.7k;W:W4:G5,E5:blue;R:R3:D5,D25:10k;W:W5:E25,G25:yellow;R:R4:J18,J27:2.2k;P:P2:H25,H26,H27:50k:2,B;W:W6:I26,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "BBD Chorus",
            pots: ["RATE", "MIX", "DEPTH", "TONE"],
            defaults: [0.45, 0.50, 0.70, 0.65],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:J6,GN6:100k;B:B1:F6,F13:MN3005:1,3;C:C2:H13,H16:1u;R:R2:I16,I18:2.2k;W:W2:G18,E18:blue;P:P4:D18,D19,D20:25k:4,B;C:C3:C19,GNB19:22n;W:W3:G6,E6:blue;C:C4:D6,D15:1u;W:W4:E15,G15:yellow;R:R7:J15,J19:10k;R:R8:J18,J21:10k;P:P2:I19,I20,I21:50k:2,B;C:C5:H20,H22:1u;R:R3:G22,G4:470k;O:U1:F22,F24,F26:TL072;R:R4:I24,I26:10k;R:R5:H24,H23:22k;C:C6:G23,GN23:4.7u;C:C7:H26,H28:1u;R:R6:I28,I30:1k;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Octavia",
            pots: ["BOOST", "VOL", "POT 3", "POT 4"],
            defaults: [0.80, 0.65, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I4:100n;W:W2:J5,GN5:black;P:P1:H5,H6,H4:50k:1,A;C:C2:I6,I8:100n;Q:Q1:F10,F8,F9:2N5088;R:R1:H10,H8:470k;R:R2:G8,GN8:100k;R:R3:J10,VP10:2.2k;R:R4:J9,GN9:220;C:C3:G10,G12:4.7u;T:T1:F12,GN12,F15,GN16,F17:XFMR_CT;D:D1:H15,H19:1N34A;D:D2:G17,G19:1N34A;R:R5:J19,GN19:4.7k;C:C4:I19,I21:100n;Q:Q2:F23,F21,F22:2N5088;R:R6:H23,H21:470k;R:R7:J23,VP23:10k;R:R8:J22,GN22:470;C:C5:G23,G26:100n;W:W3:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W4:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Dyna Comp",
            pots: ["SENS", "OUTPUT", "POT 3", "POT 4"],
            defaults: [0.70, 0.70, 0.50, 0.50],
            dsl: "R:R_v1:J4,VP4:10k;R:R_v2:I4,GN4:10k;C:C0:H4,GN5:10u;X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I5:100n;R:R1:H5,H7:22k;R:R2:G7,G4:1k;W:W2:J8,J4:red;A:A1:F7,F8,F11,E12:CA3080;R:R3:I11,I4:27k;R:R_abc:D12,VPB12:18k;W:W3:G11,E11:blue;C:C3:D11,D14:2.2u;Q:Q1:E16,E14,E15:2N3904;R:R4:C16,C14:470k;R:R5:D16,VPB16:10k;R:R6:D15,GNB15:330;C:C4:B16,B18:1u;W:W4:A19,GNB19:black;P:P1:C19,C20,C18:50k:1,A;C:C5:D20,D22:1u;D:D1:GNB22,C22:1N4148;D:D2:B22,B23:1N4148;C:C6:C23,GNB23:4.7u;R:R7:D23,GNB24:100k;R:R8:E23,E25:10k;Q:Q2:D27,D25,D26:2N3904;W:W5:A26,GNB26:black;W:W6:C27,C12:purple;C:C2:H11,H25:1u;W:W7:J26,GN26:black;P:P2:G26,G28,G25:100k:2,A;W:W8:H28,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Valvecaster",
            pots: ["GAIN", "VOL", "TONE", "POT 4"],
            defaults: [0.85, 0.70, 0.60, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,J2:orange;C:C1:I2,I6:100n;R:R1:J6,GN6:1M;E:E1:F8,F6,F7:12AU7;R:R2:J8,VP8:33k;R:R3:J7,GN7:470;W:W2:G7,E7:blue;C:C2:D7,GNB7:22u;C:C3:H8,H11:47n;W:W3:J12,GN12:black;P:P1:I12,I13,I11:100k:1,A;C:C4:H13,H16:47n;R:R4:J16,GN16:1M;E:E2:F18,F16,F17:12AU7;R:R5:J18,VP18:33k;R:R6:J17,GN17:470;W:W4:G17,E17:blue;C:C5:D17,GNB17:22u;C:C6:H18,H21:47n;R:R7:I21,I23:10k;W:W5:F23,E23:blue;P:P3:D23,D24,D25:50k:3,B;C:C7:C24,GNB24:10n;W:W6:G23,G26:yellow;W:W7:J27,GN27:black;P:P2:H27,H29,H26:100k:2,A;W:W8:I29,I30:green;X:OUT1:J30,GN30:OUT"
        },
        {
            name: "Blank Board",
            pots: ["POT 1", "POT 2", "POT 3", "POT 4"],
            defaults: [0.50, 0.50, 0.50, 0.50],
            dsl: "X:IN1:J1,GN1:IN;W:W1:I1,I30:orange;X:OUT1:J30,GN30:OUT"
        }
    ];

    const WIRE_COLORS = {
        red: "#ef4444", black: "#1e293b", orange: "#f97316",
        yellow: "#eab308", green: "#22c55e", blue: "#3b82f6",
        purple: "#a855f7", white: "#e2e8f0"
    };

    const EIA_COLORS = [
        "#111111", "#8b4513", "#dc2626", "#f97316", "#eab308",
        "#16a34a", "#2563eb", "#7c3aed", "#64748b", "#f8fafc"
    ];

    const TOOL_DEFAULTS = {
        W: { val: "blue", pins: 2, prompts: ["Start hole", "End hole"] },
        X: { val: "IN", pins: 2, prompts: ["Tip (Signal) hole", "Sleeve (GND) hole"] },
        R: { val: "10k", pins: 2, prompts: ["Lead 1 hole", "Lead 2 hole"] },
        C: { val: "100n", pins: 2, prompts: ["Pin 1 (+) hole", "Pin 2 (-) hole"] },
        L: { val: "100m", pins: 2, prompts: ["Lead 1 hole", "Lead 2 hole"] },
        D: { val: "1N4148", pins: 2, prompts: ["Anode (+) hole", "Cathode (-/band) hole"] },
        Q: { val: "2N5088", pins: 3, prompts: ["Collector (C) hole", "Base (B) hole", "Emitter (E) hole"] },
        J: { val: "J201", pins: 3, prompts: ["Drain (D) hole", "Gate (G) hole", "Source (S) hole"] },
        M: { val: "BS170", pins: 3, prompts: ["Drain (D) hole", "Gate (G) hole", "Source (S) hole"] },
        P: { val: "100k", pins: 3, extra: "1,A", prompts: ["Lug 1 (CCW) hole", "Wiper (Mid) hole", "Lug 3 (CW) hole"] },
        O: { val: "TL072", pins: 3, prompts: ["Non-Inv (+) hole", "Inv (-) hole", "Output hole"] },
        V: { val: "VTL5C1", pins: 4, extra: "1,3", prompts: ["LDR 1 hole", "LDR 2 hole", "LED+ hole", "LED- hole"] },
        S: { val: "A", pins: 3, extra: "", prompts: ["Common (Com) hole", "Throw A hole", "Throw B hole"] },
        B: { val: "PT2399", pins: 2, extra: "1,3", prompts: ["Audio In hole", "Delayed Out hole"] },
        A: { val: "CA3080", pins: 4, extra: "", prompts: ["Non-Inv (+) hole", "Inv (-) hole", "Output hole", "Iabc Bias hole"] },
        T: { val: "XFMR_CT", pins: 5, prompts: ["Primary 1 hole", "Primary 2 hole", "Sec 1 hole", "Sec CT hole", "Sec 2 hole"] },
        E: { val: "12AU7", pins: 3, prompts: ["Plate (P) hole", "Grid (G) hole", "Cathode (K) hole"] }
    };

    // Geometry for 30-column breadboard (viewBox 820 x 278)
    const COL_START_X = 60;
    const COL_STEP_X = 25;
    const ROW_Y = {
        VP: 26, GN: 42,
        J: 72, I: 88, H: 104, G: 120, F: 136,
        E: 164, D: 180, C: 196, B: 212, A: 228,
        GNB: 252, VPB: 268
    };

    function holeToXY(name) {
        if (!name) return null;
        const h = name.trim().toUpperCase();
        if (h === "IN") return { x: 24, y: 150 };
        if (h === "OUT") return { x: 796, y: 150 };
        if (h === "VCC" || h === "+9V") return { x: COL_START_X, y: ROW_Y.VP };
        if (h === "GND") return { x: COL_START_X, y: ROW_Y.GN };
        const m = /^(VPB|GNB|VP|GN|[A-J])(\d+)$/.exec(h);
        if (!m) return null;
        const row = m[1];
        const col = parseInt(m[2], 10);
        if (col < 1 || col > 30 || !(row in ROW_Y)) return null;
        return { x: COL_START_X + (col - 1) * COL_STEP_X, y: ROW_Y[row] };
    }

    function holeStripKey(name) {
        const h = (name || "").trim().toUpperCase();
        if (h === "IN") return "IN";
        if (h === "OUT") return "OUT";
        if (h === "VCC" || h === "+9V" || h.startsWith("VP")) return "VCC";
        if (h === "GND" || h.startsWith("GN")) return "GND";
        const m = /^([A-J])(\d+)$/.exec(h);
        if (!m) return h;
        const r = m[1], c = m[2];
        return (r >= "F" ? "T" : "B") + c;
    }

    function parseEngVal(str) {
        if (!str) return 10000;
        const s = str.trim();
        const mults = { p: 1e-12, n: 1e-9, u: 1e-6, m: 1e-3, k: 1e3, K: 1e3, M: 1e6, G: 1e9 };
        const m = /^([0-9.]+)\s*([pnumkKMG]?)/.exec(s);
        if (!m) return 10000;
        const base = parseFloat(m[1]);
        const mult = m[2] && mults[m[2]] ? mults[m[2]] : 1;
        return (isNaN(base) || base <= 0) ? 10000 : base * mult;
    }

    function resistorBands(valStr) {
        let r = parseEngVal(valStr);
        if (r < 1) r = 1;
        let exp = Math.floor(Math.log10(r)) - 1;
        let sig = Math.round(r / Math.pow(10, exp));
        if (sig >= 100) { sig = Math.round(sig / 10); exp += 1; }
        if (sig < 10) { sig = 10; }
        const d1 = Math.floor(sig / 10) % 10;
        const d2 = sig % 10;
        const multCol = exp === -1 ? "#d4af37" : exp === -2 ? "#cbd5e1" : (EIA_COLORS[Math.max(0, Math.min(9, exp))] || "#111");
        return [EIA_COLORS[d1], EIA_COLORS[d2], multCol, "#d4af37"];
    }

    function parseDSL(dsl) {
        const list = [];
        if (!dsl) return list;
        const entries = dsl.split(";");
        for (let i = 0; i < entries.length; ++i) {
            const e = entries[i].trim();
            if (!e) continue;
            const f = e.split(":");
            if (f.length < 3) continue;
            const type = f[0].trim().toUpperCase();
            const id = f[1].trim();
            const pins = f[2].split(",").map(p => p.trim().toUpperCase()).filter(Boolean);
            const val = f[3] ? f[3].trim() : "";
            const extra = f[4] ? f[4].trim() : "";
            if (pins.length >= 2 || (type === "X" && pins.length >= 1)) {
                list.push({ type, id, pins, val, extra });
            }
        }
        return list;
    }

    function serializeDSL(list) {
        return list.map(c => {
            let s = c.type + ":" + c.id + ":" + c.pins.join(",") + ":" + (c.val || "");
            if (c.extra) s += ":" + c.extra;
            return s;
        }).join(";");
    }

    function svgEl(tag, attrs) {
        const el = document.createElementNS(SVG_NS, tag);
        if (attrs) {
            for (const k in attrs) el.setAttribute(k, attrs[k]);
        }
        return el;
    }

    // Main lifecycle
    const root = event.icon[0];
    const st = event.data;

    function updateKnobVisual(symbol, value) {
        const unit = root.querySelector('[data-bb-knob="' + symbol + '"]');
        if (!unit) return;
        const min = parseFloat(unit.getAttribute("data-min"));
        const max = parseFloat(unit.getAttribute("data-max"));
        const clamped = Math.max(min, Math.min(max, value));
        unit.setAttribute("data-val", String(clamped));
        const norm = (clamped - min) / (max - min);
        const angle = -135 + norm * 270;
        const ptr = unit.querySelector(".bb-knob-ptr");
        if (ptr) ptr.style.transform = "rotate(" + angle.toFixed(1) + "deg)";
        const valEl = unit.querySelector('[data-bb-val="' + symbol + '"]');
        if (valEl) {
            if (symbol === "vcc") valEl.textContent = clamped.toFixed(1) + "V";
            else if (symbol === "input_level" || symbol === "output_level") {
                valEl.textContent = (clamped >= 0 ? "+" : "") + clamped.toFixed(1);
            } else {
                valEl.textContent = Math.round(clamped * 100) + "%";
            }
        }
    }

    function updateStatusPill() {
        const el = root.querySelector('[data-bb="status"]');
        if (!el) return;
        const code = Math.round(st.circuitStatus || 0);
        const nodes = Math.round(st.nodeCount || 0);
        el.className = "bb-status-pill";
        if (code === 0) {
            el.classList.add("bb-status-ok");
            el.textContent = "OK · " + nodes + " nodes";
        } else if (code === 1) {
            el.classList.add("bb-status-warn");
            el.textContent = "OPEN PATH";
        } else if (code === 2) {
            el.classList.add("bb-status-err");
            el.textContent = "SHORTED RAIL!";
        } else {
            el.classList.add("bb-status-err");
            el.textContent = "CIRCUIT ERR";
        }
    }

    function updatePotLabelsFromCircuit() {
        const labels = ["POT 1", "POT 2", "POT 3", "POT 4"];
        if (st.currentPreset >= 0 && st.currentPreset < PRESETS.length &&
            serializeDSL(st.components) === PRESETS[st.currentPreset].dsl) {
            for (let i = 0; i < 4; ++i) labels[i] = PRESETS[st.currentPreset].pots[i];
        } else {
            for (const c of st.components) {
                if (c.type === "P") {
                    const idx = Math.max(0, Math.min(3, (parseInt((c.extra || "1").split(",")[0], 10) || 1) - 1));
                    labels[idx] = c.id + " " + c.val;
                } else if (c.type === "V" && (c.val === "OPTO_LFO" || c.pins.length < 4)) {
                    const ep = (c.extra || "1,3").split(",");
                    const rIdx = Math.max(0, Math.min(3, (parseInt(ep[0], 10) || 1) - 1));
                    const dIdx = Math.max(0, Math.min(3, (parseInt(ep[1], 10) || 3) - 1));
                    labels[rIdx] = "RATE";
                    labels[dIdx] = "DEPTH";
                } else if (c.type === "B") {
                    const ep = (c.extra || "1,3").split(",");
                    const rIdx = Math.max(0, Math.min(3, (parseInt(ep[0], 10) || 1) - 1));
                    if (c.val === "MN3005") {
                        const dIdx = Math.max(0, Math.min(3, (parseInt(ep[1], 10) || 3) - 1));
                        labels[rIdx] = "RATE";
                        labels[dIdx] = "DEPTH";
                    } else {
                        labels[rIdx] = "TIME";
                    }
                } else if (c.type === "S" && c.extra) {
                    const idx = parseInt(c.extra, 10) - 1;
                    if (idx >= 0 && idx <= 3) labels[idx] = "SW " + c.id;
                } else if (c.type === "A" && c.pins.length < 4 && c.extra) {
                    const idx = parseInt(c.extra, 10) - 1;
                    if (idx >= 0 && idx <= 3) labels[idx] = "BIAS";
                }
            }
        }
        for (let i = 0; i < 4; ++i) {
            const el = root.querySelector('[data-bb-label="pot' + (i + 1) + '"]');
            if (el) el.textContent = labels[i];
        }
    }

    function pushCircuitToDSP() {
        const dsl = serializeDSL(st.components);
        st.lastSentDsl = dsl;
        updatePotLabelsFromCircuit();
        if (funcs && typeof funcs.patch_set === "function") {
            funcs.patch_set(CIRCUIT_URI, "s", dsl);
        }
    }

    function nextIdFor(type, val) {
        let maxN = 0;
        let prefix = type === "O" ? "U" : type;
        if (type === "X") prefix = (val === "OUT") ? "OUT" : "IN";
        for (const c of st.components) {
            if (c.id && c.id.startsWith(prefix)) {
                const n = parseInt(c.id.slice(prefix.length), 10);
                if (!isNaN(n) && n > maxN) maxN = n;
            }
        }
        return prefix + (maxN + 1);
    }

    function activeToolPinInfo() {
        const cfg = TOOL_DEFAULTS[st.tool];
        if (st.tool === "V" && st.toolVal === "OPTO_LFO") {
            return { pins: 2, prompts: ["LDR 1 hole", "LDR 2 hole"] };
        }
        if (st.tool === "T" && st.toolVal !== "XFMR_CT") {
            return { pins: 4, prompts: ["Primary 1 hole", "Primary 2 hole", "Sec 1 hole", "Sec 2 hole"] };
        }
        if (st.tool === "A" && st.toolExtra) {
            return { pins: 3, prompts: ["Non-Inv (+) hole", "Inv (-) hole", "Output hole"] };
        }
        return { pins: cfg.pins, prompts: cfg.prompts };
    }

    function renderToolOptions() {
        const box = root.querySelector('[data-bb="tool-opts"]');
        if (!box) return;
        box.innerHTML = "";
        if (st.tool === "select") {
            const span = document.createElement("span");
            span.textContent = "Click any component to edit/delete · Hover holes to trace strips";
            box.appendChild(span);
            return;
        }
        const pinInfo = activeToolPinInfo();
        const stepIdx = st.pendingPins.length;
        const prompt = document.createElement("span");
        prompt.style.color = "#fbbf24";
        prompt.style.fontWeight = "600";
        prompt.textContent = "[" + (stepIdx + 1) + "/" + pinInfo.pins + "] Click " + pinInfo.prompts[stepIdx] + ":";
        box.appendChild(prompt);

        const makeSel = (opts, cur, onChg) => {
            const sel = document.createElement("select");
            sel.className = "bb-select";
            opts.forEach(o => {
                const val = Array.isArray(o) ? o[0] : o;
                const txt = Array.isArray(o) ? o[1] : o;
                const opt = document.createElement("option");
                opt.value = val; opt.textContent = txt;
                if (val === cur) opt.selected = true;
                sel.appendChild(opt);
            });
            sel.addEventListener("mousedown", e => e.stopPropagation());
            sel.addEventListener("change", () => onChg(sel.value));
            return sel;
        };

        if (st.tool === "W") {
            box.appendChild(makeSel(Object.keys(WIRE_COLORS), st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "X") {
            box.appendChild(makeSel(["IN", "OUT"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "R") {
            box.appendChild(makeSel(["100", "220", "390", "470", "1k", "2.2k", "4.7k", "10k", "22k", "33k", "47k", "100k", "470k", "1M", "2.2M"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "C") {
            box.appendChild(makeSel(["100p", "1n", "4.7n", "10n", "22n", "47n", "100n", "220n", "1u", "2.2u", "4.7u", "10u", "22u", "47u", "100u"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "L") {
            box.appendChild(makeSel(["10m", "50m", "100m", "250m", "500m", "1"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "D") {
            box.appendChild(makeSel(["1N4148", "1N914", "1N34A", "LED_RED", "LED_GRN", "BAT41", "1N4001", "Z3V3", "Z5V1"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "Q") {
            box.appendChild(makeSel(["2N5088", "BC108", "2N3904", "2N2222", "AC128", "2N3906", "MPSA18"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "J") {
            box.appendChild(makeSel(["J201", "2N5457", "MPF102", "2N5485"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "M") {
            box.appendChild(makeSel(["BS170", "2N7000", "IRF510"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "O") {
            box.appendChild(makeSel(["TL072", "LM308", "JRC4558", "LM741", "NE5532"], st.toolVal, v => { st.toolVal = v; }));
        } else if (st.tool === "V") {
            box.appendChild(makeSel(["VTL5C1", "VTL5C3", "OPTO_LFO"], st.toolVal, v => {
                st.toolVal = v;
                st.pendingPins = [];
                renderToolOptions();
                renderBoard();
            }));
            if (st.toolVal === "OPTO_LFO") {
                const parts = (st.toolExtra || "1,3").split(",");
                box.appendChild(makeSel(["1", "2", "3", "4"], parts[0] || "1", v => {
                    st.toolExtra = v + "," + ((st.toolExtra || "1,3").split(",")[1] || "3");
                }));
                box.appendChild(makeSel(["1", "2", "3", "4"], parts[1] || "3", v => {
                    st.toolExtra = ((st.toolExtra || "1,3").split(",")[0] || "1") + "," + v;
                }));
            }
        } else if (st.tool === "P") {
            box.appendChild(makeSel(["1k", "5k", "10k", "20k", "50k", "100k", "250k", "500k", "1M"], st.toolVal, v => { st.toolVal = v; }));
            const parts = (st.toolExtra || "1,A").split(",");
            box.appendChild(makeSel(["1", "2", "3", "4"], parts[0] || "1", v => {
                st.toolExtra = v + "," + ((st.toolExtra || "1,A").split(",")[1] || "A");
            }));
            box.appendChild(makeSel(["A", "B", "C"], parts[1] || "A", v => {
                st.toolExtra = ((st.toolExtra || "1,A").split(",")[0] || "1") + "," + v;
            }));
        } else if (st.tool === "S") {
            box.appendChild(makeSel([["A", "Pos A"], ["B", "Pos B"]], st.toolVal || "A", v => { st.toolVal = v; }));
            box.appendChild(makeSel([["", "Static"], ["1", "Knob 1"], ["2", "Knob 2"], ["3", "Knob 3"], ["4", "Knob 4"]], st.toolExtra || "", v => { st.toolExtra = v; }));
        } else if (st.tool === "B") {
            box.appendChild(makeSel(["PT2399", "MN3005"], st.toolVal, v => {
                st.toolVal = v;
                renderToolOptions();
            }));
            const parts = (st.toolExtra || "1,3").split(",");
            box.appendChild(makeSel([["1", "K1"], ["2", "K2"], ["3", "K3"], ["4", "K4"]], parts[0] || "1", v => {
                st.toolExtra = v + "," + ((st.toolExtra || "1,3").split(",")[1] || "3");
            }));
            if (st.toolVal === "MN3005") {
                box.appendChild(makeSel([["1", "D:K1"], ["2", "D:K2"], ["3", "D:K3"], ["4", "D:K4"]], parts[1] || "3", v => {
                    st.toolExtra = ((st.toolExtra || "1,3").split(",")[0] || "1") + "," + v;
                }));
            }
        } else if (st.tool === "A") {
            box.appendChild(makeSel(["CA3080", "LM13700"], st.toolVal, v => { st.toolVal = v; }));
            box.appendChild(makeSel([["", "4-Pin Iabc"], ["1", "3-Pin K1"], ["2", "3-Pin K2"], ["3", "3-Pin K3"], ["4", "3-Pin K4"]], st.toolExtra || "", v => {
                st.toolExtra = v;
                st.pendingPins = [];
                renderToolOptions();
                renderBoard();
            }));
        } else if (st.tool === "T") {
            box.appendChild(makeSel(["XFMR_CT", "XFMR_1_1", "XFMR_1_2"], st.toolVal, v => {
                st.toolVal = v;
                st.pendingPins = [];
                renderToolOptions();
                renderBoard();
            }));
        } else if (st.tool === "E") {
            box.appendChild(makeSel(["12AU7", "12AX7", "6418"], st.toolVal, v => { st.toolVal = v; }));
        }

        if (st.pendingPins.length > 0) {
            const cancel = document.createElement("button");
            cancel.type = "button";
            cancel.className = "bb-btn-sm";
            cancel.textContent = "Cancel";
            cancel.addEventListener("mousedown", e => e.stopPropagation());
            cancel.addEventListener("click", () => {
                st.pendingPins = [];
                renderToolOptions();
                renderBoard();
            });
            box.appendChild(cancel);
        }
    }

    function renderInspector() {
        const insp = root.querySelector('[data-bb="inspector"]');
        if (!insp) return;
        insp.innerHTML = "";
        if (st.selectedIdx < 0 || st.selectedIdx >= st.components.length) {
            const hint = document.createElement("span");
            hint.className = "bb-hint";
            hint.textContent = "Click any part to edit its value/model or delete it. Select a part tool above to place new components.";
            insp.appendChild(hint);
            return;
        }
        const c = st.components[st.selectedIdx];

        const typeLabelMap = { X: "Jack", S: "Switch", B: "Delay/BBD", A: "OTA", T: "Xfmr", E: "Tube" };
        const tag = document.createElement("span");
        tag.className = "bb-insp-tag";
        tag.textContent = c.id + " (" + (typeLabelMap[c.type] || c.type) + ")";
        insp.appendChild(tag);

        const pins = document.createElement("span");
        pins.className = "bb-insp-pins";
        if (c.type === "X" && c.pins.length >= 2) {
            pins.textContent = "[Tip:" + c.pins[0] + " · Gnd:" + c.pins[1] + "]";
        } else if (c.type === "S" && c.pins.length >= 3) {
            pins.textContent = "[Com:" + c.pins[0] + " A:" + c.pins[1] + " B:" + c.pins[2] + "]";
        } else if (c.type === "E" && c.pins.length >= 3) {
            pins.textContent = "[P:" + c.pins[0] + " G:" + c.pins[1] + " K:" + c.pins[2] + "]";
        } else {
            pins.textContent = "[" + c.pins.join(" → ") + "]";
        }
        insp.appendChild(pins);

        const commitEdit = () => {
            st.undoStack.push(serializeDSL(st.components));
            renderBoard();
            pushCircuitToDSP();
        };

        if (c.type === "R" || c.type === "C" || c.type === "L") {
            const inp = document.createElement("input");
            inp.className = "bb-input";
            inp.style.width = "76px";
            inp.value = c.val;
            inp.addEventListener("mousedown", e => e.stopPropagation());
            inp.addEventListener("change", () => {
                const v = inp.value.trim();
                if (v) { c.val = v; commitEdit(); }
            });
            insp.appendChild(inp);
        } else if (c.type === "D" || c.type === "Q" || c.type === "J" || c.type === "M" || c.type === "O" || c.type === "W" || c.type === "X" || c.type === "E") {
            const listMap = {
                D: ["1N4148", "1N914", "1N34A", "LED_RED", "LED_GRN", "BAT41", "1N4001", "Z3V3", "Z5V1"],
                Q: ["2N5088", "BC108", "2N3904", "2N2222", "AC128", "2N3906", "MPSA18"],
                J: ["J201", "2N5457", "MPF102", "2N5485"],
                M: ["BS170", "2N7000", "IRF510"],
                O: ["TL072", "LM308", "JRC4558", "LM741", "NE5532"],
                W: Object.keys(WIRE_COLORS),
                X: ["IN", "OUT"],
                E: ["12AU7", "12AX7", "6418"]
            };
            const sel = document.createElement("select");
            sel.className = "bb-select";
            listMap[c.type].forEach(optVal => {
                const o = document.createElement("option");
                o.value = optVal; o.textContent = c.type === "X" ? (optVal === "OUT" ? "OUT Jack" : "IN Jack") : optVal;
                if (optVal === (c.val || "IN").toUpperCase()) o.selected = true;
                sel.appendChild(o);
            });
            sel.addEventListener("mousedown", e => e.stopPropagation());
            sel.addEventListener("change", () => {
                c.val = sel.value;
                if (c.type === "X") c.id = nextIdFor("X", c.val);
                commitEdit();
                renderInspector();
            });
            insp.appendChild(sel);
        } else if (c.type === "S") {
            const selPos = document.createElement("select");
            selPos.className = "bb-select";
            [["A", "Pos A"], ["B", "Pos B"]].forEach(pair => {
                const o = document.createElement("option");
                o.value = pair[0]; o.textContent = pair[1];
                if (pair[0] === ((c.val || "A").toUpperCase() === "B" ? "B" : "A")) o.selected = true;
                selPos.appendChild(o);
            });
            selPos.addEventListener("mousedown", e => e.stopPropagation());
            selPos.addEventListener("change", () => { c.val = selPos.value; commitEdit(); });
            insp.appendChild(selPos);

            const selK = document.createElement("select");
            selK.className = "bb-select";
            [["", "Static"], ["1", "Knob 1"], ["2", "Knob 2"], ["3", "Knob 3"], ["4", "Knob 4"]].forEach(pair => {
                const o = document.createElement("option");
                o.value = pair[0]; o.textContent = pair[1];
                if (pair[0] === (c.extra || "")) o.selected = true;
                selK.appendChild(o);
            });
            selK.addEventListener("mousedown", e => e.stopPropagation());
            selK.addEventListener("change", () => { c.extra = selK.value; commitEdit(); });
            insp.appendChild(selK);

            const tog = document.createElement("button");
            tog.type = "button";
            tog.className = "bb-btn-sm";
            tog.textContent = "Toggle A/B";
            tog.addEventListener("mousedown", e => e.stopPropagation());
            tog.addEventListener("click", () => {
                c.val = ((c.val || "A").toUpperCase() === "B") ? "A" : "B";
                commitEdit();
                renderInspector();
            });
            insp.appendChild(tog);
        } else if (c.type === "B") {
            const selM = document.createElement("select");
            selM.className = "bb-select";
            ["PT2399", "MN3005"].forEach(m => {
                const o = document.createElement("option");
                o.value = m; o.textContent = m;
                if (m === (c.val || "PT2399").toUpperCase()) o.selected = true;
                selM.appendChild(o);
            });
            selM.addEventListener("mousedown", e => e.stopPropagation());
            selM.addEventListener("change", () => { c.val = selM.value; commitEdit(); renderInspector(); });
            insp.appendChild(selM);

            const ep = (c.extra || "1,3").split(",");
            const selR = document.createElement("select");
            selR.className = "bb-select";
            ["1", "2", "3", "4"].forEach(k => {
                const o = document.createElement("option");
                o.value = k; o.textContent = ((c.val === "MN3005") ? "Rate K" : "Time K") + k;
                if (k === (ep[0] || "1")) o.selected = true;
                selR.appendChild(o);
            });
            selR.addEventListener("mousedown", e => e.stopPropagation());
            selR.addEventListener("change", () => {
                const cur = (c.extra || "1,3").split(",");
                c.extra = (c.val === "MN3005") ? (selR.value + "," + (cur[1] || "3")) : selR.value;
                commitEdit();
            });
            insp.appendChild(selR);

            if (c.val === "MN3005") {
                const selD = document.createElement("select");
                selD.className = "bb-select";
                ["1", "2", "3", "4"].forEach(k => {
                    const o = document.createElement("option");
                    o.value = k; o.textContent = "Depth K" + k;
                    if (k === (ep[1] || "3")) o.selected = true;
                    selD.appendChild(o);
                });
                selD.addEventListener("mousedown", e => e.stopPropagation());
                selD.addEventListener("change", () => {
                    const cur = (c.extra || "1,3").split(",");
                    c.extra = (cur[0] || "1") + "," + selD.value;
                    commitEdit();
                });
                insp.appendChild(selD);
            }
        } else if (c.type === "A") {
            const selM = document.createElement("select");
            selM.className = "bb-select";
            ["CA3080", "LM13700"].forEach(m => {
                const o = document.createElement("option");
                o.value = m; o.textContent = m;
                if (m === (c.val || "CA3080").toUpperCase()) o.selected = true;
                selM.appendChild(o);
            });
            selM.addEventListener("mousedown", e => e.stopPropagation());
            selM.addEventListener("change", () => { c.val = selM.value; commitEdit(); });
            insp.appendChild(selM);

            if (c.pins.length < 4) {
                const selK = document.createElement("select");
                selK.className = "bb-select";
                ["1", "2", "3", "4"].forEach(k => {
                    const o = document.createElement("option");
                    o.value = k; o.textContent = "Bias K" + k;
                    if (k === (c.extra || "1")) o.selected = true;
                    selK.appendChild(o);
                });
                selK.addEventListener("mousedown", e => e.stopPropagation());
                selK.addEventListener("change", () => { c.extra = selK.value; commitEdit(); });
                insp.appendChild(selK);
            }
        } else if (c.type === "T") {
            const opts = c.pins.length >= 5 ? ["XFMR_CT"] : ["XFMR_1_1", "XFMR_1_2"];
            const selM = document.createElement("select");
            selM.className = "bb-select";
            opts.forEach(m => {
                const o = document.createElement("option");
                o.value = m; o.textContent = m;
                if (m === (c.val || opts[0]).toUpperCase()) o.selected = true;
                selM.appendChild(o);
            });
            selM.addEventListener("mousedown", e => e.stopPropagation());
            selM.addEventListener("change", () => { c.val = selM.value; commitEdit(); });
            insp.appendChild(selM);
        } else if (c.type === "V") {
            const isLfo = c.val === "OPTO_LFO" || c.pins.length < 4;
            if (!isLfo) {
                const sel = document.createElement("select");
                sel.className = "bb-select";
                ["VTL5C1", "VTL5C3"].forEach(optVal => {
                    const o = document.createElement("option");
                    o.value = optVal; o.textContent = optVal;
                    if (optVal === c.val) o.selected = true;
                    sel.appendChild(o);
                });
                sel.addEventListener("mousedown", e => e.stopPropagation());
                sel.addEventListener("change", () => { c.val = sel.value; commitEdit(); });
                insp.appendChild(sel);
            } else {
                const ep = (c.extra || "1,3").split(",");
                const selR = document.createElement("select");
                selR.className = "bb-select";
                ["1", "2", "3", "4"].forEach(k => {
                    const o = document.createElement("option");
                    o.value = k; o.textContent = "Rate K" + k;
                    if (k === (ep[0] || "1")) o.selected = true;
                    selR.appendChild(o);
                });
                selR.addEventListener("mousedown", e => e.stopPropagation());
                selR.addEventListener("change", () => {
                    const cur = (c.extra || "1,3").split(",");
                    c.extra = selR.value + "," + (cur[1] || "3");
                    commitEdit();
                });
                insp.appendChild(selR);

                const selD = document.createElement("select");
                selD.className = "bb-select";
                ["1", "2", "3", "4"].forEach(k => {
                    const o = document.createElement("option");
                    o.value = k; o.textContent = "Depth K" + k;
                    if (k === (ep[1] || "3")) o.selected = true;
                    selD.appendChild(o);
                });
                selD.addEventListener("mousedown", e => e.stopPropagation());
                selD.addEventListener("change", () => {
                    const cur = (c.extra || "1,3").split(",");
                    c.extra = (cur[0] || "1") + "," + selD.value;
                    commitEdit();
                });
                insp.appendChild(selD);
            }
        } else if (c.type === "P") {
            const inp = document.createElement("input");
            inp.className = "bb-input";
            inp.style.width = "64px";
            inp.value = c.val;
            inp.addEventListener("mousedown", e => e.stopPropagation());
            inp.addEventListener("change", () => {
                const v = inp.value.trim();
                if (v) { c.val = v; commitEdit(); }
            });
            insp.appendChild(inp);

            const ep = (c.extra || "1,A").split(",");
            const selIdx = document.createElement("select");
            selIdx.className = "bb-select";
            ["1", "2", "3", "4"].forEach(k => {
                const o = document.createElement("option");
                o.value = k; o.textContent = "Knob " + k;
                if (k === (ep[0] || "1")) o.selected = true;
                selIdx.appendChild(o);
            });
            selIdx.addEventListener("mousedown", e => e.stopPropagation());
            selIdx.addEventListener("change", () => {
                const cur = (c.extra || "1,A").split(",");
                c.extra = selIdx.value + "," + (cur[1] || "A");
                commitEdit();
            });
            insp.appendChild(selIdx);

            const selTaper = document.createElement("select");
            selTaper.className = "bb-select";
            [["A", "Log A"], ["B", "Lin B"], ["C", "RevLog C"]].forEach(pair => {
                const o = document.createElement("option");
                o.value = pair[0]; o.textContent = pair[1];
                if (pair[0] === (ep[1] || "A")) o.selected = true;
                selTaper.appendChild(o);
            });
            selTaper.addEventListener("mousedown", e => e.stopPropagation());
            selTaper.addEventListener("change", () => {
                const cur = (c.extra || "1,A").split(",");
                c.extra = (cur[0] || "1") + "," + selTaper.value;
                commitEdit();
            });
            insp.appendChild(selTaper);
        }

        // Flip polarity / Tip-Sleeve button for 2-pin polarized devices (D, C, X)
        if ((c.type === "D" || c.type === "C" || c.type === "X") && c.pins.length >= 2) {
            const flip = document.createElement("button");
            flip.type = "button";
            flip.className = "bb-btn-sm";
            flip.textContent = "Flip";
            flip.addEventListener("mousedown", e => e.stopPropagation());
            flip.addEventListener("click", () => {
                c.pins = [c.pins[1], c.pins[0]];
                commitEdit();
                renderInspector();
            });
            insp.appendChild(flip);
        }

        const del = document.createElement("button");
        del.type = "button";
        del.className = "bb-btn-sm bb-btn-danger";
        del.textContent = "Delete";
        del.addEventListener("mousedown", e => e.stopPropagation());
        del.addEventListener("click", () => {
            st.undoStack.push(serializeDSL(st.components));
            st.components.splice(st.selectedIdx, 1);
            st.selectedIdx = -1;
            renderBoard();
            renderInspector();
            pushCircuitToDSP();
        });
        insp.appendChild(del);
    }

    function onHoleClick(holeName) {
        if (st.tool === "select") {
            st.selectedIdx = -1;
            renderInspector();
            renderBoard();
            return;
        }
        const pinInfo = activeToolPinInfo();
        st.pendingPins.push(holeName);
        if (st.pendingPins.length >= pinInfo.pins) {
            st.undoStack.push(serializeDSL(st.components));
            let extraVal = "";
            if (st.tool === "P") extraVal = st.toolExtra || "1,A";
            else if (st.tool === "V" && st.toolVal === "OPTO_LFO") extraVal = st.toolExtra || "1,3";
            else if (st.tool === "B") {
                const ep = (st.toolExtra || "1,3").split(",");
                extraVal = (st.toolVal === "MN3005") ? ((ep[0] || "1") + "," + (ep[1] || "3")) : (ep[0] || "1");
            } else if (st.tool === "S" && st.toolExtra) extraVal = st.toolExtra;
            else if (st.tool === "A" && st.toolExtra) extraVal = st.toolExtra;
            const newComp = {
                type: st.tool,
                id: nextIdFor(st.tool, st.toolVal),
                pins: st.pendingPins.slice(),
                val: st.toolVal,
                extra: extraVal
            };
            st.components.push(newComp);
            st.selectedIdx = st.components.length - 1;
            st.pendingPins = [];
            // Smart UX: after placing an IN jack when no OUT jack exists, switch to OUT
            if (st.tool === "X" && st.toolVal === "IN") {
                const hasOut = st.components.some(c => c.type === "X" && (c.val || "").toUpperCase() === "OUT");
                if (!hasOut) st.toolVal = "OUT";
            }
            renderToolOptions();
            renderInspector();
            renderBoard();
            pushCircuitToDSP();
        } else {
            renderToolOptions();
            renderBoard();
        }
    }

    function drawComponentSVG(layer, comp, idx) {
        const g = svgEl("g", {
            class: "bb-comp-group" + (idx === st.selectedIdx ? " bb-comp-selected" : "")
        });
        g.addEventListener("mousedown", e => e.stopPropagation());
        g.addEventListener("click", e => {
            e.stopPropagation();
            if (st.tool === "select") {
                st.selectedIdx = idx;
                renderInspector();
                renderBoard();
            }
        });

        const pts = comp.pins.map(holeToXY);
        if (pts.some(p => !p)) return;

        if (comp.type === "W") {
            const p1 = pts[0], p2 = pts[1];
            const col = WIRE_COLORS[comp.val] || "#3b82f6";
            const mx = (p1.x + p2.x) * 0.5;
            const my = (p1.y + p2.y) * 0.5;
            const dx = p2.x - p1.x, dy = p2.y - p1.y;
            const dist = Math.hypot(dx, dy);
            const lift = Math.min(18, Math.max(6, dist * 0.14));
            const nx = dist > 1 ? -dy / dist : 0;
            const ny = dist > 1 ? dx / dist : -1;
            const cx = mx + nx * lift * 0.5;
            const cy = my + ny * lift * 0.5 - 4;
            const d = "M " + p1.x + " " + p1.y + " Q " + cx.toFixed(1) + " " + cy.toFixed(1) + " " + p2.x + " " + p2.y;
            g.appendChild(svgEl("path", { d, fill: "none", stroke: "rgba(0,0,0,0.4)", "stroke-width": 4.2, "stroke-linecap": "round" }));
            g.appendChild(svgEl("path", { d, fill: "none", stroke: col, "stroke-width": 2.8, "stroke-linecap": "round" }));
            g.appendChild(svgEl("circle", { cx: p1.x, cy: p1.y, r: 2.5, fill: "#cbd5e1", stroke: "#0f172a", "stroke-width": 0.8 }));
            g.appendChild(svgEl("circle", { cx: p2.x, cy: p2.y, r: 2.5, fill: "#cbd5e1", stroke: "#0f172a", "stroke-width": 0.8 }));
        } else if (comp.type === "R") {
            const p1 = pts[0], p2 = pts[1];
            const mx = (p1.x + p2.x) * 0.5, my = (p1.y + p2.y) * 0.5;
            const ang = Math.atan2(p2.y - p1.y, p2.x - p1.x) * 180 / Math.PI;
            // Leads
            g.appendChild(svgEl("line", { x1: p1.x, y1: p1.y, x2: p2.x, y2: p2.y, stroke: "#94a3b8", "stroke-width": 2 }));
            // Resistor body with 4 EIA color bands
            const bg = svgEl("g", { transform: "translate(" + mx + "," + my + ") rotate(" + ang.toFixed(1) + ")" });
            bg.appendChild(svgEl("rect", { x: -13, y: -4.5, width: 26, height: 9, rx: 3, fill: "#e6c896", stroke: "#7c5f32", "stroke-width": 0.9 }));
            const bands = resistorBands(comp.val);
            [-8, -3.5, 1, 7].forEach((bx, bi) => {
                bg.appendChild(svgEl("rect", { x: bx, y: -4.2, width: 2.6, height: 8.4, fill: bands[bi] }));
            });
            g.appendChild(bg);
            const lbl = svgEl("text", { x: mx, y: my - 7, "text-anchor": "middle", "font-size": "8", "font-weight": "700", fill: "#1e293b", stroke: "#f1efe8", "stroke-width": "2", "paint-order": "stroke" });
            lbl.textContent = comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "C") {
            const p1 = pts[0], p2 = pts[1];
            const mx = (p1.x + p2.x) * 0.5, my = (p1.y + p2.y) * 0.5;
            const capF = parseEngVal(comp.val);
            const isElec = capF >= 1e-6;
            g.appendChild(svgEl("line", { x1: p1.x, y1: p1.y, x2: mx, y2: my, stroke: "#94a3b8", "stroke-width": 1.8 }));
            g.appendChild(svgEl("line", { x1: p2.x, y1: p2.y, x2: mx, y2: my, stroke: "#94a3b8", "stroke-width": 1.8 }));
            if (isElec) {
                g.appendChild(svgEl("circle", { cx: mx, cy: my, r: 8.5, fill: "#1d4ed8", stroke: "#0f172a", "stroke-width": 1 }));
                g.appendChild(svgEl("path", { d: "M " + (mx + 3.5) + " " + (my - 7.5) + " A 8.5 8.5 0 0 1 " + (mx + 3.5) + " " + (my + 7.5), fill: "none", stroke: "#cbd5e1", "stroke-width": 2.4 }));
                g.appendChild(svgEl("circle", { cx: mx, cy: my, r: 3.5, fill: "#93c5fd", opacity: "0.45" }));
            } else {
                g.appendChild(svgEl("ellipse", { cx: mx, cy: my, rx: 8, ry: 6, fill: "#d97706", stroke: "#78350f", "stroke-width": 1 }));
            }
            const lbl = svgEl("text", { x: mx, y: my - 9.5, "text-anchor": "middle", "font-size": "8", "font-weight": "700", fill: "#1e293b", stroke: "#f1efe8", "stroke-width": "2", "paint-order": "stroke" });
            lbl.textContent = comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "L") {
            const p1 = pts[0], p2 = pts[1];
            const mx = (p1.x + p2.x) * 0.5, my = (p1.y + p2.y) * 0.5;
            const ang = Math.atan2(p2.y - p1.y, p2.x - p1.x) * 180 / Math.PI;
            g.appendChild(svgEl("line", { x1: p1.x, y1: p1.y, x2: p2.x, y2: p2.y, stroke: "#94a3b8", "stroke-width": 1.8 }));
            const bg = svgEl("g", { transform: "translate(" + mx + "," + my + ") rotate(" + ang.toFixed(1) + ")" });
            bg.appendChild(svgEl("rect", { x: -12, y: -5, width: 24, height: 10, rx: 4, fill: "#b45309", stroke: "#451a03", "stroke-width": 1 }));
            [-7, -2.5, 2, 6.5].forEach(lx => {
                bg.appendChild(svgEl("line", { x1: lx, y1: -4.5, x2: lx, y2: 4.5, stroke: "#f59e0b", "stroke-width": 1.5 }));
            });
            g.appendChild(bg);
            const lbl = svgEl("text", { x: mx, y: my - 8, "text-anchor": "middle", "font-size": "8", "font-weight": "700", fill: "#1e293b", stroke: "#f1efe8", "stroke-width": "2", "paint-order": "stroke" });
            lbl.textContent = comp.val + "H";
            g.appendChild(lbl);
        } else if (comp.type === "D") {
            const p1 = pts[0], p2 = pts[1]; // anode -> cathode
            const mx = (p1.x + p2.x) * 0.5, my = (p1.y + p2.y) * 0.5;
            const ang = Math.atan2(p2.y - p1.y, p2.x - p1.x) * 180 / Math.PI;
            g.appendChild(svgEl("line", { x1: p1.x, y1: p1.y, x2: p2.x, y2: p2.y, stroke: "#94a3b8", "stroke-width": 1.8 }));
            const isLedRed = comp.val === "LED_RED";
            const isLedGrn = comp.val === "LED_GRN";
            if (isLedRed || isLedGrn) {
                const fill = isLedRed ? "#ef4444" : "#22c55e";
                g.appendChild(svgEl("circle", { cx: mx, cy: my, r: 7.5, fill, stroke: "#0f172a", "stroke-width": 1 }));
                g.appendChild(svgEl("circle", { cx: mx - 2, cy: my - 2, r: 2.3, fill: "#ffffff", opacity: "0.65" }));
            } else {
                const bg = svgEl("g", { transform: "translate(" + mx + "," + my + ") rotate(" + ang.toFixed(1) + ")" });
                const isZener = comp.val === "Z3V3" || comp.val === "Z5V1";
                const bodyCol = isZener ? "#0284c7" : (comp.val === "1N34A" ? "#f59e0b" : (comp.val === "1N4001" ? "#1e293b" : "#ea580c"));
                const bandCol = (comp.val === "1N4001" || isZener) ? "#e2e8f0" : "#111827";
                bg.appendChild(svgEl("rect", { x: -10, y: -4, width: 20, height: 8, rx: 2.5, fill: bodyCol, stroke: "#0f172a", "stroke-width": 0.9 }));
                bg.appendChild(svgEl("rect", { x: 4.5, y: -3.7, width: 3, height: 7.4, fill: bandCol }));
                g.appendChild(bg);
            }
            const lbl = svgEl("text", { x: mx, y: my - 8.5, "text-anchor": "middle", "font-size": "7.5", "font-weight": "700", fill: "#1e293b", stroke: "#f1efe8", "stroke-width": "2", "paint-order": "stroke" });
            lbl.textContent = comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "Q") {
            // Collector, Base, Emitter
            const pc = pts[0], pb = pts[1], pe = pts[2];
            const cx = (pc.x + pb.x + pe.x) / 3;
            const cy = (pc.y + pb.y + pe.y) / 3 - 10;
            const isGe = comp.val === "AC128";
            [pc, pb, pe].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: "#64748b", "stroke-width": 1.8 }));
                const t = svgEl("text", { x: pt.x, y: pt.y + 9, "text-anchor": "middle", "font-size": "7", "font-weight": "800", fill: "#0f172a" });
                t.textContent = ["C", "B", "E"][pi];
                g.appendChild(t);
            });
            if (isGe) {
                // Vintage metal TO-18 can
                g.appendChild(svgEl("circle", { cx, cy, r: 10, fill: "#cbd5e1", stroke: "#334155", "stroke-width": 1.2 }));
                g.appendChild(svgEl("circle", { cx, cy, r: 7, fill: "#94a3b8", opacity: "0.5" }));
            } else {
                // Black TO-92 D-shaped package
                g.appendChild(svgEl("path", {
                    d: "M " + (cx - 10) + " " + (cy + 5) + " L " + (cx + 10) + " " + (cy + 5) + " A 10 10 0 1 0 " + (cx - 10) + " " + (cy + 5) + " Z",
                    fill: "#1e293b", stroke: "#020617", "stroke-width": 1
                }));
            }
            const lbl = svgEl("text", { x: cx, y: cy - 11, "text-anchor": "middle", "font-size": "8", "font-weight": "800", fill: "#0f172a", stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = comp.id + " " + comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "P") {
            const p1 = pts[0], pw = pts[1], p3 = pts[2];
            const cx = (p1.x + pw.x + p3.x) / 3;
            const cy = (p1.y + pw.y + p3.y) / 3 - 8;
            const ep = (comp.extra || "1,A").split(",");
            const pNum = ep[0] || "1";
            [p1, pw, p3].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: "#64748b", "stroke-width": 1.8 }));
                g.appendChild(svgEl("circle", { cx: pt.x, cy: pt.y, r: 2.2, fill: pi === 1 ? "#f59e0b" : "#94a3b8" }));
            });
            g.appendChild(svgEl("rect", { x: cx - 12, y: cy - 9, width: 24, height: 18, rx: 3, fill: "#0369a1", stroke: "#0c4a6e", "stroke-width": 1.1 }));
            g.appendChild(svgEl("circle", { cx, cy, r: 5.5, fill: "#e2e8f0", stroke: "#0c4a6e", "stroke-width": 0.9 }));
            g.appendChild(svgEl("line", { x1: cx - 3.5, y1: cy, x2: cx + 3.5, y2: cy, stroke: "#0c4a6e", "stroke-width": 1.4 }));
            const lbl = svgEl("text", { x: cx, y: cy - 11, "text-anchor": "middle", "font-size": "8", "font-weight": "800", fill: "#0369a1", stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = "K" + pNum + " " + comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "O") {
            const pp = pts[0], pm = pts[1], po = pts[2];
            const cx = (pp.x + pm.x + po.x) / 3;
            const cy = (pp.y + pm.y + po.y) / 3;
            [pp, pm, po].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: "#94a3b8", "stroke-width": 2 }));
                const t = svgEl("text", { x: pt.x, y: pt.y - 5, "text-anchor": "middle", "font-size": "7.5", "font-weight": "800", fill: "#dc2626" });
                t.textContent = ["+", "-", "O"][pi];
                g.appendChild(t);
            });
            g.appendChild(svgEl("rect", { x: cx - 17, y: cy - 11, width: 34, height: 22, rx: 2, fill: "#18181b", stroke: "#52525b", "stroke-width": 1.1 }));
            g.appendChild(svgEl("circle", { cx: cx - 13, cy, r: 2.5, fill: "#3f3f46" }));
            const lbl = svgEl("text", { x: cx + 2, y: cy + 3, "text-anchor": "middle", "font-size": "7.5", "font-weight": "700", fill: "#e4e4e7" });
            lbl.textContent = comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "J" || comp.type === "M") {
            // Drain, Gate, Source (TO-92 style, indigo/gold for JFET, teal/slate for MOSFET)
            const pd = pts[0], pg = pts[1], ps = pts[2];
            const cx = (pd.x + pg.x + ps.x) / 3;
            const cy = (pd.y + pg.y + ps.y) / 3 - 10;
            const isJfet = comp.type === "J";
            const bodyFill = isJfet ? "#312e81" : "#115e59";
            const accentCol = isJfet ? "#fbbf24" : "#2dd4bf";
            [pd, pg, ps].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: "#64748b", "stroke-width": 1.8 }));
                const t = svgEl("text", { x: pt.x, y: pt.y + 9, "text-anchor": "middle", "font-size": "7", "font-weight": "800", fill: bodyFill });
                t.textContent = ["D", "G", "S"][pi];
                g.appendChild(t);
            });
            g.appendChild(svgEl("path", {
                d: "M " + (cx - 10) + " " + (cy + 5) + " L " + (cx + 10) + " " + (cy + 5) + " A 10 10 0 1 0 " + (cx - 10) + " " + (cy + 5) + " Z",
                fill: bodyFill, stroke: "#020617", "stroke-width": 1
            }));
            g.appendChild(svgEl("line", { x1: cx - 7, y1: cy + 2, x2: cx + 7, y2: cy + 2, stroke: accentCol, "stroke-width": 1.6 }));
            const lbl = svgEl("text", { x: cx, y: cy - 11, "text-anchor": "middle", "font-size": "8", "font-weight": "800", fill: bodyFill, stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = comp.id + " " + comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "V") {
            // Matte-black tubular Vactrol / Optocoupler with glowing optical LED dot
            const isLfo = comp.val === "OPTO_LFO" || pts.length < 4;
            let cx = 0, cy = 0;
            pts.forEach(pt => { cx += pt.x; cy += pt.y; });
            cx /= pts.length;
            cy /= pts.length;
            pts.forEach((pt, pi) => {
                const isLed = !isLfo && pi >= 2;
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: isLed ? "#f87171" : "#94a3b8", "stroke-width": 1.8 }));
                g.appendChild(svgEl("circle", { cx: pt.x, cy: pt.y, r: 2.2, fill: isLed ? "#ef4444" : "#38bdf8" }));
            });
            g.appendChild(svgEl("rect", { x: cx - 18, y: cy - 8.5, width: 36, height: 17, rx: 6, fill: "#111827", stroke: "#475569", "stroke-width": 1.2 }));
            // Glowing internal optical LED indicator
            g.appendChild(svgEl("circle", { cx: cx - 11, cy, r: 3, fill: isLfo ? "#f59e0b" : "#ef4444", stroke: "#fef08a", "stroke-width": 0.6 }));
            const lbl = svgEl("text", { x: cx + 3.5, y: cy + 2.8, "text-anchor": "middle", "font-size": "6.8", "font-weight": "700", fill: "#e2e8f0" });
            lbl.textContent = isLfo ? "LFO-OPT" : comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "S") {
            // Miniature SPDT Toggle Switch (Com, Throw A, Throw B)
            const pc = pts[0], pa = pts[1], pb = pts[2];
            const cx = (pc.x + pa.x + pb.x) / 3;
            const cy = (pc.y + pa.y + pb.y) / 3 - 7;
            const isB = (comp.val || "A").toUpperCase() === "B";
            [pc, pa, pb].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: "#64748b", "stroke-width": 1.8 }));
                g.appendChild(svgEl("circle", { cx: pt.x, cy: pt.y, r: 2.2, fill: pi === 0 ? "#f59e0b" : ((pi === 2 && isB) || (pi === 1 && !isB) ? "#22c55e" : "#94a3b8") }));
            });
            g.appendChild(svgEl("rect", { x: cx - 13, y: cy - 8, width: 26, height: 16, rx: 3, fill: "#334155", stroke: "#94a3b8", "stroke-width": 1.2 }));
            // Metallic bat toggle lever
            const tiltX = isB ? (cx + 6) : (cx - 6);
            g.appendChild(svgEl("circle", { cx, cy, r: 4, fill: "#cbd5e1", stroke: "#0f172a", "stroke-width": 0.8 }));
            g.appendChild(svgEl("line", { x1: cx, y1: cy, x2: tiltX, y2: cy - 6, stroke: "#f8fafc", "stroke-width": 2.6, "stroke-linecap": "round" }));
            const lbl = svgEl("text", { x: cx, y: cy - 10, "text-anchor": "middle", "font-size": "7.5", "font-weight": "800", fill: "#334155", stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = comp.id + (comp.extra ? (" K" + comp.extra) : (" " + (isB ? "B" : "A")));
            g.appendChild(lbl);
        } else if (comp.type === "B") {
            // Wide DIP Analog Delay / BBD IC (PT2399 / MN3005)
            const pIn = pts[0], pOut = pts[1];
            const cx = (pIn.x + pOut.x) * 0.5;
            const cy = (pIn.y + pOut.y) * 0.5;
            const isBbd = (comp.val || "").toUpperCase() === "MN3005";
            g.appendChild(svgEl("line", { x1: pIn.x, y1: pIn.y, x2: cx, y2: cy, stroke: "#94a3b8", "stroke-width": 2 }));
            g.appendChild(svgEl("line", { x1: pOut.x, y1: pOut.y, x2: cx, y2: cy, stroke: "#94a3b8", "stroke-width": 2 }));
            g.appendChild(svgEl("circle", { cx: pIn.x, cy: pIn.y, r: 2.4, fill: "#38bdf8" }));
            g.appendChild(svgEl("circle", { cx: pOut.x, cy: pOut.y, r: 2.4, fill: "#4ade80" }));
            g.appendChild(svgEl("rect", { x: cx - 24, y: cy - 11, width: 48, height: 22, rx: 2.5, fill: isBbd ? "#1e1b4b" : "#172554", stroke: isBbd ? "#818cf8" : "#38bdf8", "stroke-width": 1.2 }));
            g.appendChild(svgEl("circle", { cx: cx - 19, cy, r: 2.4, fill: "#64748b" }));
            const lbl = svgEl("text", { x: cx + 2, y: cy + 3, "text-anchor": "middle", "font-size": "7.5", "font-weight": "800", fill: "#e0f2fe" });
            lbl.textContent = comp.val || "PT2399";
            g.appendChild(lbl);
        } else if (comp.type === "A") {
            // Operational Transconductance Amplifier IC (CA3080 / LM13700)
            let cx = 0, cy = 0;
            pts.forEach(pt => { cx += pt.x; cy += pt.y; });
            cx /= pts.length; cy /= pts.length;
            const pLabels = ["+", "-", "O", "Ib"];
            pts.forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: pi === 3 ? "#f59e0b" : "#94a3b8", "stroke-width": 1.9 }));
                const t = svgEl("text", { x: pt.x, y: pt.y - 5, "text-anchor": "middle", "font-size": "7", "font-weight": "800", fill: pi === 3 ? "#d97706" : "#059669" });
                t.textContent = pLabels[pi] || "";
                g.appendChild(t);
            });
            g.appendChild(svgEl("rect", { x: cx - 20, y: cy - 11, width: 40, height: 22, rx: 2.5, fill: "#064e3b", stroke: "#34d399", "stroke-width": 1.2 }));
            g.appendChild(svgEl("circle", { cx: cx - 15, cy, r: 2.2, fill: "#10b981" }));
            const lbl = svgEl("text", { x: cx + 2, y: cy + 2.8, "text-anchor": "middle", "font-size": "7.2", "font-weight": "800", fill: "#ecfdf5" });
            lbl.textContent = comp.val || "CA3080";
            g.appendChild(lbl);
        } else if (comp.type === "T") {
            // Vintage Steel-Core Copper-Wound Audio Transformer (4-pin or 5-pin CT)
            let cx = 0, cy = 0;
            pts.forEach(pt => { cx += pt.x; cy += pt.y; });
            cx /= pts.length; cy /= pts.length;
            pts.forEach((pt, pi) => {
                const isSec = pi >= 2;
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy, stroke: isSec ? "#f59e0b" : "#94a3b8", "stroke-width": 1.9 }));
                g.appendChild(svgEl("circle", { cx: pt.x, cy: pt.y, r: 2.2, fill: isSec ? "#f59e0b" : "#cbd5e1" }));
            });
            g.appendChild(svgEl("rect", { x: cx - 18, y: cy - 13, width: 36, height: 26, rx: 3, fill: "#334155", stroke: "#94a3b8", "stroke-width": 1.3 }));
            // Twin copper bobbins + center lamination core bar
            g.appendChild(svgEl("rect", { x: cx - 14, y: cy - 9, width: 11, height: 18, rx: 1.5, fill: "#b45309", stroke: "#f59e0b", "stroke-width": 0.8 }));
            g.appendChild(svgEl("rect", { x: cx + 3, y: cy - 9, width: 11, height: 18, rx: 1.5, fill: "#b45309", stroke: "#f59e0b", "stroke-width": 0.8 }));
            g.appendChild(svgEl("line", { x1: cx, y1: cy - 11, x2: cx, y2: cy + 11, stroke: "#cbd5e1", "stroke-width": 1.5 }));
            const lbl = svgEl("text", { x: cx, y: cy - 15, "text-anchor": "middle", "font-size": "7.5", "font-weight": "800", fill: "#78350f", stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = comp.val || "XFMR";
            g.appendChild(lbl);
        } else if (comp.type === "E") {
            // Glowing Starved-Plate Glass Vacuum Triode Tube (Plate, Grid, Cathode)
            const pp = pts[0], pg = pts[1], pk = pts[2];
            const cx = (pp.x + pg.x + pk.x) / 3;
            const cy = (pp.y + pg.y + pk.y) / 3 - 13;
            [pp, pg, pk].forEach((pt, pi) => {
                g.appendChild(svgEl("line", { x1: pt.x, y1: pt.y, x2: cx, y2: cy + 8, stroke: "#94a3b8", "stroke-width": 1.8 }));
                const t = svgEl("text", { x: pt.x, y: pt.y + 9, "text-anchor": "middle", "font-size": "7", "font-weight": "800", fill: "#9a3412" });
                t.textContent = ["P", "G", "K"][pi];
                g.appendChild(t);
            });
            // Warm glowing filament halo
            g.appendChild(svgEl("circle", { cx, cy: cy + 2, r: 9.5, fill: "#fb923c", opacity: "0.35" }));
            // Glass envelope dome
            g.appendChild(svgEl("rect", { x: cx - 10, y: cy - 14, width: 20, height: 24, rx: 9, fill: "rgba(30,41,59,0.82)", stroke: "#cbd5e1", "stroke-width": 1.3 }));
            // Silver getter crown at top
            g.appendChild(svgEl("path", { d: "M " + (cx - 7.5) + " " + (cy - 7) + " A 7.5 7 0 0 1 " + (cx + 7.5) + " " + (cy - 7), fill: "#94a3b8", opacity: "0.6" }));
            // Glowing orange-gold heater core
            g.appendChild(svgEl("circle", { cx, cy: cy + 2, r: 4.2, fill: "#f97316" }));
            g.appendChild(svgEl("circle", { cx, cy: cy + 2, r: 2, fill: "#fef08a" }));
            const lbl = svgEl("text", { x: cx, y: cy - 16, "text-anchor": "middle", "font-size": "8", "font-weight": "800", fill: "#9a3412", stroke: "#f1efe8", "stroke-width": "2.2", "paint-order": "stroke" });
            lbl.textContent = comp.id + " " + comp.val;
            g.appendChild(lbl);
        } else if (comp.type === "X") {
            // Breadboard-mount 1/4" TS Audio Jack (Tip = signal, Sleeve = GND)
            const isOut = (comp.val || "").toUpperCase() === "OUT";
            const accent = isOut ? "#22c55e" : "#f97316";
            const accentLight = isOut ? "#4ade80" : "#fb923c";
            const pTip = pts[0];
            const pSlv = pts.length >= 2 ? pts[1] : null;
            const mx = pSlv ? (pTip.x + pSlv.x) * 0.5 : pTip.x;
            const my = pSlv ? (pTip.y + pSlv.y) * 0.5 : (pTip.y - 14);
            // Tip (Signal) lead & pin dot
            g.appendChild(svgEl("line", { x1: pTip.x, y1: pTip.y, x2: mx, y2: my, stroke: accent, "stroke-width": 2.2 }));
            g.appendChild(svgEl("circle", { cx: pTip.x, cy: pTip.y, r: 2.6, fill: accentLight, stroke: "#0f172a", "stroke-width": 0.7 }));
            // Sleeve (GND) lead & pin dot
            if (pSlv) {
                g.appendChild(svgEl("line", { x1: pSlv.x, y1: pSlv.y, x2: mx, y2: my, stroke: "#64748b", "stroke-width": 2.0 }));
                g.appendChild(svgEl("circle", { cx: pSlv.x, cy: pSlv.y, r: 2.4, fill: "#60a5fa", stroke: "#0f172a", "stroke-width": 0.7 }));
            }
            // Dark anodized 1/4" jack module housing
            g.appendChild(svgEl("rect", {
                x: mx - 13, y: my - 9, width: 26, height: 18, rx: 4,
                fill: "#1e293b", stroke: accent, "stroke-width": 1.4
            }));
            // Metallic 1/4" barrel collar + dark jack socket aperture
            g.appendChild(svgEl("circle", { cx: mx - 6, cy: my, r: 4.8, fill: "#94a3b8", stroke: "#e2e8f0", "stroke-width": 0.8 }));
            g.appendChild(svgEl("circle", { cx: mx - 6, cy: my, r: 2.4, fill: "#020617" }));
            // IN / OUT silkscreen label
            const lbl = svgEl("text", {
                x: mx + 5.2, y: my + 2.6, "text-anchor": "middle",
                "font-size": isOut ? "6.2" : "7.2", "font-weight": "800", fill: accentLight
            });
            lbl.textContent = isOut ? "OUT" : "IN";
            g.appendChild(lbl);
        }

        layer.appendChild(g);
    }

    function renderBoard() {
        const svg = root.querySelector('[data-bb="svg"]');
        if (!svg) return;
        svg.innerHTML = "";

        // Detect if a legacy saved netlist still references off-board "IN"/"OUT" holes
        let hasLegacyIn = false, hasLegacyOut = false;
        st.components.forEach(c => {
            (c.pins || []).forEach(p => {
                const u = (p || "").toUpperCase();
                if (u === "IN") hasLegacyIn = true;
                if (u === "OUT") hasLegacyOut = true;
            });
        });

        // Breadboard ABS body (full-width centered 30-column board)
        svg.appendChild(svgEl("rect", { x: 16, y: 10, width: 788, height: 266, rx: 8, fill: "#f2efe7", stroke: "#9ca3af", "stroke-width": 1.5 }));
        // Top & bottom power rail tint bands
        svg.appendChild(svgEl("rect", { x: 48, y: 18, width: 748, height: 32, rx: 3, fill: "#e7e3d8" }));
        svg.appendChild(svgEl("rect", { x: 48, y: 244, width: 748, height: 28, rx: 3, fill: "#e7e3d8" }));
        // Red +9V and Blue GND rail lines
        svg.appendChild(svgEl("line", { x1: 52, y1: 20, x2: 792, y2: 20, stroke: "#dc2626", "stroke-width": 2 }));
        svg.appendChild(svgEl("line", { x1: 52, y1: 48, x2: 792, y2: 48, stroke: "#2563eb", "stroke-width": 2 }));
        svg.appendChild(svgEl("line", { x1: 52, y1: 246, x2: 792, y2: 246, stroke: "#2563eb", "stroke-width": 2 }));
        svg.appendChild(svgEl("line", { x1: 52, y1: 274, x2: 792, y2: 274, stroke: "#dc2626", "stroke-width": 2 }));

        // Center DIP ravine groove
        svg.appendChild(svgEl("rect", { x: 48, y: 145, width: 748, height: 10, rx: 2, fill: "#d6d2c7", stroke: "#bbb6a8", "stroke-width": 0.8 }));

        // Rail +/- labels
        [["+9V", 29, "#dc2626"], ["GND", 45, "#2563eb"], ["GND", 255, "#2563eb"], ["+9V", 271, "#dc2626"]].forEach(r => {
            const t = svgEl("text", { x: 44, y: r[1], "text-anchor": "end", "font-size": "7.5", "font-weight": "800", fill: r[2] });
            t.textContent = r[0];
            svg.appendChild(t);
        });

        // Row labels A (bottom) -> J (top), matching a physical horizontal breadboard
        ["J", "I", "H", "G", "F", "E", "D", "C", "B", "A"].forEach(r => {
            const t = svgEl("text", { x: 44, y: ROW_Y[r] + 3, "text-anchor": "end", "font-size": "8", "font-weight": "700", fill: "#64748b" });
            t.textContent = r;
            svg.appendChild(t);
        });

        // Column numbers 1..30 (every column, bolder every 5)
        for (let col = 1; col <= 30; ++col) {
            const cx = COL_START_X + (col - 1) * COL_STEP_X;
            const t = svgEl("text", {
                x: cx, y: 61, "text-anchor": "middle",
                "font-size": (col === 1 || col % 5 === 0) ? "8" : "6.8",
                "font-weight": (col === 1 || col % 5 === 0) ? "800" : "500",
                fill: (col === 1 || col % 5 === 0) ? "#334155" : "#94a3b8"
            });
            t.textContent = String(col);
            svg.appendChild(t);
        }

        // Strip highlight layer
        const hlLayer = svgEl("g", {});
        svg.appendChild(hlLayer);

        // Pin holes layer
        const holeLayer = svgEl("g", {});
        const allHoles = [];
        if (hasLegacyIn) allHoles.push("IN");
        if (hasLegacyOut) allHoles.push("OUT");
        for (let col = 1; col <= 30; ++col) {
            ["VP", "GN", "J", "I", "H", "G", "F", "E", "D", "C", "B", "A", "GNB", "VPB"].forEach(r => {
                allHoles.push(r + col);
            });
        }

        const holeElementsByStrip = {};
        allHoles.forEach(hName => {
            const xy = holeToXY(hName);
            const sk = holeStripKey(hName);
            const isJack = (hName === "IN" || hName === "OUT");
            const isPending = st.pendingPins.indexOf(hName) >= 0;

            const circle = svgEl("rect", {
                x: xy.x - (isJack ? 5 : 3.2),
                y: xy.y - (isJack ? 5 : 3.2),
                width: isJack ? 10 : 6.4,
                height: isJack ? 10 : 6.4,
                rx: isJack ? 5 : 1.2,
                fill: isPending ? "#f59e0b" : (isJack ? "#0f172a" : "#3b4252"),
                stroke: isPending ? "#fef08a" : (isJack ? "#94a3b8" : "#9ca3af"),
                "stroke-width": isPending ? 1.8 : 0.8
            });
            holeLayer.appendChild(circle);

            if (!holeElementsByStrip[sk]) holeElementsByStrip[sk] = [];
            holeElementsByStrip[sk].push(circle);

            // Larger invisible click target for effortless clicking/touch
            const hit = svgEl("circle", {
                cx: xy.x, cy: xy.y, r: isJack ? 11 : 7.5,
                fill: "transparent", class: "bb-hole-hit"
            });
            hit.addEventListener("mouseenter", () => {
                (holeElementsByStrip[sk] || []).forEach(el => {
                    el.setAttribute("data-orig-fill", el.getAttribute("fill"));
                    el.setAttribute("fill", "#f59e0b");
                });
            });
            hit.addEventListener("mouseleave", () => {
                (holeElementsByStrip[sk] || []).forEach(el => {
                    const orig = el.getAttribute("data-orig-fill");
                    if (orig) el.setAttribute("fill", orig);
                });
            });
            hit.addEventListener("mousedown", e => e.stopPropagation());
            hit.addEventListener("click", e => {
                e.stopPropagation();
                onHoleClick(hName);
            });
            holeLayer.appendChild(hit);
        });
        svg.appendChild(holeLayer);

        // Components layer (wires first, then parts on top)
        const wireLayer = svgEl("g", {});
        const partLayer = svgEl("g", {});
        st.components.forEach((c, idx) => {
            if (c.type === "W") drawComponentSVG(wireLayer, c, idx);
            else drawComponentSVG(partLayer, c, idx);
        });
        svg.appendChild(wireLayer);
        svg.appendChild(partLayer);

        // Pending pin rubber-band markers
        if (st.pendingPins.length > 0) {
            const pLayer = svgEl("g", {});
            st.pendingPins.forEach((pn, i) => {
                const xy = holeToXY(pn);
                if (!xy) return;
                pLayer.appendChild(svgEl("circle", { cx: xy.x, cy: xy.y, r: 6.5, fill: "none", stroke: "#f59e0b", "stroke-width": 2 }));
                const t = svgEl("text", { x: xy.x, y: xy.y - 9, "text-anchor": "middle", "font-size": "8", "font-weight": "800", fill: "#d97706" });
                t.textContent = String(i + 1);
                pLayer.appendChild(t);
            });
            svg.appendChild(pLayer);
        }
    }

    function bindKnobs() {
        const units = root.querySelectorAll("[data-bb-knob]");
        units.forEach(unit => {
            const symbol = unit.getAttribute("data-bb-knob");
            const min = parseFloat(unit.getAttribute("data-min"));
            const max = parseFloat(unit.getAttribute("data-max"));

            unit.addEventListener("mousedown", e => {
                e.stopPropagation();
                e.preventDefault();
                const startY = e.clientY;
                const startVal = parseFloat(unit.getAttribute("data-val"));

                const onMove = ev => {
                    const dy = startY - ev.clientY;
                    const sens = ev.shiftKey ? 0.0015 : 0.0055;
                    const next = Math.max(min, Math.min(max, startVal + dy * sens * (max - min)));
                    updateKnobVisual(symbol, next);
                    if (funcs && typeof funcs.set_port_value === "function") {
                        funcs.set_port_value(symbol, next);
                    }
                };
                const onUp = () => {
                    window.removeEventListener("mousemove", onMove);
                    window.removeEventListener("mouseup", onUp);
                };
                window.addEventListener("mousemove", onMove);
                window.addEventListener("mouseup", onUp);
            });

            unit.addEventListener("dblclick", e => {
                e.stopPropagation();
                let defVal = 0.5;
                if (symbol === "vcc") defVal = 9.0;
                else if (symbol === "input_level" || symbol === "output_level") defVal = 0.0;
                else if (st.currentPreset >= 0 && st.currentPreset < PRESETS.length) {
                    const pi = parseInt(symbol.replace("pot", ""), 10) - 1;
                    if (pi >= 0 && pi < 4) defVal = PRESETS[st.currentPreset].defaults[pi];
                }
                updateKnobVisual(symbol, defVal);
                if (funcs && typeof funcs.set_port_value === "function") {
                    funcs.set_port_value(symbol, defVal);
                }
            });
        });
    }

    if (event.type === "start") {
        st.currentPreset = 1;
        st.components = parseDSL(PRESETS[1].dsl);
        st.undoStack = [];
        st.selectedIdx = -1;
        st.tool = "select";
        st.toolVal = "10k";
        st.toolExtra = "1,A";
        st.pendingPins = [];
        st.circuitStatus = 0;
        st.nodeCount = 11;
        st.lastSentDsl = "";

        // Sync initial port values if supplied by host
        if (event.ports) {
            for (const sym in event.ports) {
                if (sym === "preset") {
                    const idx = Math.max(0, Math.min(PRESETS.length - 1, Math.round(event.ports[sym])));
                    st.currentPreset = idx;
                    st.components = parseDSL(PRESETS[idx].dsl);
                    const pSel = root.querySelector('[data-bb="preset"]');
                    if (pSel) pSel.value = String(idx);
                } else if (sym === "oversample") {
                    const osVal = Math.round(event.ports[sym]);
                    const osSel = root.querySelector('[data-bb="oversample"]');
                    if (osSel && (osVal === 1 || osVal === 2 || osVal === 4)) osSel.value = String(osVal);
                } else {
                    updateKnobVisual(sym, event.ports[sym]);
                }
            }
        } else {
            updateKnobVisual("pot1", 0.85);
            updateKnobVisual("pot2", 0.55);
            updateKnobVisual("pot3", 0.50);
            updateKnobVisual("pot4", 0.50);
            updateKnobVisual("vcc", 9.0);
            updateKnobVisual("input_level", 0.0);
            updateKnobVisual("output_level", 0.0);
        }

        // Bind oversampling selector
        const osSel = root.querySelector('[data-bb="oversample"]');
        if (osSel) {
            osSel.addEventListener("mousedown", e => e.stopPropagation());
            osSel.addEventListener("change", () => {
                const v = parseInt(osSel.value, 10);
                if ((v === 1 || v === 2 || v === 4) && funcs && typeof funcs.set_port_value === "function") {
                    funcs.set_port_value("oversample", v);
                }
            });
        }

        // Bind preset dropdown
        const presetSel = root.querySelector('[data-bb="preset"]');
        if (presetSel) {
            presetSel.addEventListener("mousedown", e => e.stopPropagation());
            presetSel.addEventListener("change", () => {
                const idx = parseInt(presetSel.value, 10);
                if (isNaN(idx) || idx < 0 || idx >= PRESETS.length) return;
                st.undoStack.push(serializeDSL(st.components));
                st.currentPreset = idx;
                st.components = parseDSL(PRESETS[idx].dsl);
                st.selectedIdx = -1;
                st.pendingPins = [];
                // Apply preset default pot positions
                for (let i = 0; i < 4; ++i) {
                    const sym = "pot" + (i + 1);
                    const dv = PRESETS[idx].defaults[i];
                    updateKnobVisual(sym, dv);
                    if (funcs && typeof funcs.set_port_value === "function") {
                        funcs.set_port_value(sym, dv);
                    }
                }
                if (funcs && typeof funcs.set_port_value === "function") {
                    funcs.set_port_value("preset", idx);
                }
                renderInspector();
                renderBoard();
                pushCircuitToDSP();
            });
        }

        // Bind palette tool buttons
        const toolBtns = root.querySelectorAll("[data-tool]");
        toolBtns.forEach(btn => {
            btn.addEventListener("mousedown", e => e.stopPropagation());
            btn.addEventListener("click", () => {
                const t = btn.getAttribute("data-tool");
                st.tool = t;
                st.pendingPins = [];
                if (TOOL_DEFAULTS[t]) {
                    st.toolVal = TOOL_DEFAULTS[t].val;
                    if (t === "X") {
                        const hasIn = st.components.some(c => c.type === "X" && (c.val || "IN").toUpperCase() !== "OUT");
                        const hasOut = st.components.some(c => c.type === "X" && (c.val || "").toUpperCase() === "OUT");
                        if (hasIn && !hasOut) st.toolVal = "OUT";
                    }
                    if (TOOL_DEFAULTS[t].extra !== undefined) st.toolExtra = TOOL_DEFAULTS[t].extra;
                }
                toolBtns.forEach(b => b.classList.toggle("active", b === btn));
                renderToolOptions();
                renderBoard();
            });
        });

        // Undo & Clear buttons
        const undoBtn = root.querySelector('[data-bb="undo"]');
        if (undoBtn) {
            undoBtn.addEventListener("mousedown", e => e.stopPropagation());
            undoBtn.addEventListener("click", () => {
                if (!st.undoStack.length) return;
                const prev = st.undoStack.pop();
                st.components = parseDSL(prev);
                st.selectedIdx = -1;
                st.pendingPins = [];
                renderInspector();
                renderBoard();
                pushCircuitToDSP();
            });
        }

        const clearBtn = root.querySelector('[data-bb="clear"]');
        if (clearBtn) {
            clearBtn.addEventListener("mousedown", e => e.stopPropagation());
            clearBtn.addEventListener("click", () => {
                st.undoStack.push(serializeDSL(st.components));
                st.components = [];
                st.selectedIdx = -1;
                st.pendingPins = [];
                renderInspector();
                renderBoard();
                pushCircuitToDSP();
            });
        }

        // Stop drag propagation on breadboard stage
        const stage = root.querySelector('[data-bb="stage"]');
        if (stage) stage.addEventListener("mousedown", e => e.stopPropagation());

        bindKnobs();
        renderToolOptions();
        renderInspector();
        updatePotLabelsFromCircuit();
        updateStatusPill();
        renderBoard();

        // Request active circuit from DSP (syncs restored LV2 state on reload)
        if (funcs && typeof funcs.patch_get === "function") {
            funcs.patch_get(CIRCUIT_URI);
        }
    } else if (event.type === "change") {
        // LV2 Patch notification from DSP (e.g. state restore or preset change from host settings)
        if (event.uri === CIRCUIT_URI && typeof event.value === "string") {
            if (event.value !== st.lastSentDsl) {
                st.components = parseDSL(event.value);
                st.selectedIdx = -1;
                st.pendingPins = [];
                updatePotLabelsFromCircuit();
                renderInspector();
                renderBoard();
            }
            return;
        }

        const sym = event.symbol;
        const val = event.value;
        if (sym === "out_peak") {
            const meter = root.querySelector('[data-bb="meter"]');
            if (meter) {
                const pct = Math.max(0, Math.min(100, ((val + 60) / 72) * 100));
                meter.style.width = pct.toFixed(1) + "%";
            }
        } else if (sym === "circuit_status") {
            st.circuitStatus = val;
            updateStatusPill();
        } else if (sym === "node_count") {
            st.nodeCount = val;
            updateStatusPill();
        } else if (sym === "preset") {
            const idx = Math.max(0, Math.min(PRESETS.length - 1, Math.round(val)));
            st.currentPreset = idx;
            const pSel = root.querySelector('[data-bb="preset"]');
            if (pSel) pSel.value = String(idx);
            updatePotLabelsFromCircuit();
        } else if (sym === "oversample") {
            const osVal = Math.round(val);
            const osSel = root.querySelector('[data-bb="oversample"]');
            if (osSel && (osVal === 1 || osVal === 2 || osVal === 4)) osSel.value = String(osVal);
        } else if (sym) {
            updateKnobVisual(sym, val);
        }
    }
}
