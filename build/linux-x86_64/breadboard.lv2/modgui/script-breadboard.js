function (event, funcs) {
    const CIRCUIT_URI = "https://github.com/breadboard-lv2/breadboard#circuit";
    const SVG_NS = "http://www.w3.org/2000/svg";

    const PRESETS = [
        {
            name: "Bazz Fuss",
            pots: ["DRIVE", "VOL", "POT 3", "POT 4"],
            defaults: [0.85, 0.55, 0.50, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;W:W2:A3,GN3:black;P:P1:B3,B4,B2:50k:1,A;C:C1:C4,C9:4.7u;Q:Q1:E11,E9,E10:2N5088;W:W3:A10,GN10:black;D:D1:B11,B9:1N914;R:R1:A11,VP11:10k;C:C2:C11,C18:100n;W:W4:A19,GN19:black;P:P2:D19,D21,D18:100k:2,A;W:W5:C21,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Si Fuzz Face",
            pots: ["FUZZ", "VOL", "BIAS", "POT 4"],
            defaults: [0.85, 0.55, 0.50, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:2.2u;Q:Q1:E8,E6,E7:BC108;W:W2:A7,GN7:black;R:R1:A8,VP8:33k;W:W3:C8,C12:yellow;Q:Q2:E14,E12,E13:BC108;R:R4:D13,D6:100k;W:W4:F13,E13:blue;W:W5:J11,GNB11:black;P:P1:G11,G12,G13:1k:1,C;C:C2:H12,GNB12:22u;R:R2:A14,A16:2.2k;P:P3:B16,B17,B18:10k:3,B;W:W6:A17,VP17:red;C:C3:C14,C22:22n;W:W7:A23,GN23:black;P:P2:D23,D25,D22:100k:2,A;W:W8:C25,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Ge Fuzz Face",
            pots: ["FUZZ", "VOL", "BIAS", "POT 4"],
            defaults: [0.85, 0.60, 0.50, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:2.2u;Q:Q1:E8,E6,E7:AC128;W:W2:A7,VP7:red;R:R1:A8,GN8:33k;W:W3:C8,C12:yellow;Q:Q2:E14,E12,E13:AC128;R:R4:D13,D6:100k;W:W4:F13,E13:blue;W:W5:J11,VPB11:red;P:P1:G11,G12,G13:1k:1,C;C:C2:H12,VPB12:22u;R:R2:A14,A16:2.2k;P:P3:B16,B17,B18:10k:3,B;W:W6:A17,GN17:black;C:C3:C14,C22:47n;W:W7:A23,GN23:black;P:P2:D23,D25,D22:100k:2,A;W:W8:C25,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Electra Dist",
            pots: ["DRIVE", "VOL", "TONE", "POT 4"],
            defaults: [0.75, 0.65, 0.60, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B7:100n;Q:Q1:E9,E7,E8:2N3904;R:R1:C9,C7:2.2M;R:R2:A9,VP9:10k;R:R3:F8,GNB8:470;W:W2:E8,F8:blue;P:P1:G9,G10,G11:1k:1,C;W:W3:H8,H11:yellow;C:C4:H10,GNB10:10u;C:C2:B9,B16:100n;D:D1:C16,GN16:1N4148;D:D2:GN17,C17:1N34A;W:W5:D16,D17:purple;R:R4:B17,B21:4.7k;P:P3:G21,G22,G23:50k:3,B;W:W6:E21,F21:blue;C:C3:H22,GNB22:22n;W:W8:D21,D25:yellow;W:W9:A26,GN26:black;P:P2:C26,C28,C25:100k:2,A;W:W10:B28,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "LPB-1 Boost",
            pots: ["BOOST", "POT 2", "POT 3", "POT 4"],
            defaults: [0.65, 0.50, 0.50, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B7:100n;R:R1:A7,VP7:430k;R:R2:D7,GN7:43k;Q:Q1:E9,E7,E8:2N5088;R:R3:A9,VP9:10k;R:R4:A8,GN8:390;C:C2:C9,C18:100n;W:W2:A19,GN19:black;P:P1:D19,D21,D18:100k:1,A;W:W3:C21,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Op-Amp OD",
            pots: ["DRIVE", "LEVEL", "TONE", "POT 4"],
            defaults: [0.70, 0.65, 0.60, 0.50],
            dsl: "R:R1:A4,VP4:10k;R:R2:B4,GN4:10k;C:C0:C4,GN5:10u;X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B8:100n;R:R3:D8,D4:470k;O:U1:E8,E12,E15:TL072;R:R4:F12,F10:4.7k;W:W2:E12,F12:blue;C:C2:G10,GNB10:1u;R:R5:C12,C13:10k;P:P1:B13,B14,B15:100k:1,A;W:W3:A14,A15:yellow;D:D1:D12,D15:1N4148;D:D2:A15,A12:1N4148;C:C3:C15,C20:1u;R:R6:B20,B23:2.2k;P:P3:G23,G24,G25:20k:3,B;W:W4:E23,F23:blue;C:C4:H24,GNB24:47n;W:W6:D23,D26:yellow;W:W7:A27,GN27:black;P:P2:C27,C29,C26:100k:2,A;W:W8:B29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "ProCo RAT",
            pots: ["DISTORT", "VOL", "FILTER", "POT 4"],
            defaults: [0.75, 0.70, 0.35, 0.50],
            dsl: "R:R1:A4,VP4:100k;R:R2:B4,GN4:100k;C:C0:C4,GN5:4.7u;X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;R:R8:B2,B5:1k;C:C1:C5,C7:22n;R:R3:D7,D4:1M;O:U1:E7,E11,E14:LM308;P:P1:B11,B12,B14:100k:1,A;W:W2:A12,A14:yellow;C:C6:C11,C14:100p;W:W3:D11,F11:blue;R:R4:G11,G9:47;C:C2:H9,GNB9:2.2u;R:R5:H11,H13:560;C:C3:I13,GNB13:4.7u;C:C4:D14,D17:4.7u;R:R6:C17,C19:1k;D:D1:B19,GN19:1N914;D:D2:GN20,B20:1N914;W:W4:A19,A20:purple;R:R7:D20,D22:1.5k;W:W5:E22,G22:blue;P:P3:F22,F24,F25:100k:3,A;W:W6:I24,I25:yellow;C:C5:H24,GNB24:3.3n;W:W7:G24,E26:yellow;W:W8:A27,GN27:black;P:P2:C27,C29,C26:100k:2,A;W:W9:B29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Big Muff Pi",
            pots: ["SUSTAIN", "VOL", "TONE", "POT 4"],
            defaults: [0.80, 0.65, 0.55, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B4:100n;W:W2:A5,GN5:black;P:P1:B5,B6,B4:100k:1,A;R:R1:C6,C8:10k;Q:Q1:E10,E8,E9:2N5088;R:R2:A10,VP10:10k;R:R3:B10,B8:470k;R:R4:D8,GN8:100k;R:R5:A9,GN9:150;C:C2:C10,C12:100n;R:R6:D12,D13:10k;Q:Q2:E15,E13,E14:2N5088;R:R7:A15,VP15:10k;R:R8:B15,B13:470k;R:R9:A14,GN14:100;W:W3:C13,F13:blue;W:W4:D15,F15:blue;C:C3:G15,G17:100n;D:D1:H17,H13:1N4148;D:D2:I13,I17:1N4148;C:C4:J15,J13:470p;C:C5:C15,C18:100n;C:C6:B18,B21:3.9n;R:R10:A21,GN21:39k;R:R11:D18,D19:22k;C:C7:A19,GN19:10n;P:P3:C19,C20,C21:100k:3,B;C:C8:D20,D23:100n;Q:Q3:E25,E23,E24:2N5088;R:R12:A23,VP23:470k;R:R13:B23,GN23:100k;R:R14:A25,VP25:10k;R:R15:A24,GN24:1.8k;C:C9:C25,C27:100n;W:W5:A28,GN28:black;P:P2:D28,D29,D27:100k:2,A;W:W6:C29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Crybaby Wah",
            pots: ["WAH", "VOL", "Q RES", "POT 4"],
            defaults: [0.55, 0.75, 0.70, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;R:R1:B2,B5:22k;C:C1:C5,C8:10n;Q:Q1:E10,E8,E9:2N3904;R:R2:A10,VP10:22k;R:R3:A9,GN9:390;W:W2:C10,C13:yellow;Q:Q2:E15,E13,E14:2N3904;W:W3:A15,VP15:red;R:R4:A14,GN14:10k;W:W4:D14,F14:blue;L:L1:D8,F8:500m;R:R5:G14,G8:470k;R:R6:H8,GNB8:100k;C:C2:I8,GNB9:4.7u;R:R7:B8,B11:15k;P:P3:G10,G11,G12:100k:3,B;W:W5:C11,F11:blue;W:W6:H10,H8:purple;W:W7:H11,H12:yellow;W:W8:J14,J17:yellow;W:W9:J19,GNB19:black;P:P1:G17,G18,G19:100k:1,A;C:C3:A8,A18:10n;W:W10:B18,F18:orange;C:C4:B14,B23:220n;W:W11:A24,GN24:black;P:P2:D24,D26,D23:100k:2,A;W:W12:C26,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Octave-Up",
            pots: ["DRIVE", "VOL", "OCT MIX", "POT 4"],
            defaults: [0.80, 0.70, 0.85, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;W:W2:A3,GN3:black;P:P1:B3,B4,B2:50k:1,A;C:C1:C4,C6:100n;Q:Q1:E8,E6,E7:2N5088;R:R1:A6,VP6:470k;R:R2:B6,GN6:100k;R:R3:A8,VP8:10k;R:R4:A7,GN7:1.5k;C:C3:C8,C12:100n;Q:Q2:E14,E12,E13:2N5088;R:R5:A12,VP12:470k;R:R6:B12,GN12:470k;R:R7:A14,VP14:10k;R:R8:A13,GN13:10k;C:C4:C14,C17:2.2u;R:R9:D17,GN17:22k;D:D1:B17,B20:1N34A;W:W3:D13,F13:blue;C:C5:G13,G16:2.2u;R:R12:G16,G17:10k;R:R10:H17,GNB17:22k;D:D2:I17,I20:1N34A;W:W4:E20,F20:purple;R:R11:A20,GN20:47k;C:C6:C20,GN21:1n;C:C7:D20,D24:100n;W:W5:J16,J22:yellow;W:W6:F22,E22:blue;P:P3:C22,C23,C24:100k:3,B;W:W7:B23,B26:yellow;W:W8:A27,GN27:black;P:P2:C27,C29,C26:100k:2,A;W:W9:B29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Rangemaster",
            pots: ["BOOST", "POT 2", "RANGE", "POT 4"],
            defaults: [0.75, 0.50, 0.15, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B8:4.7n;C:C2:C2,C4:47n;P:P3:D4,D5,D8:50k:3,B;W:W2:A4,A5:yellow;Q:Q1:E10,E8,E9:AC128;R:R1:A8,VP8:68k;R:R2:D8,GN8:470k;R:R3:A9,VP9:1.8k;C:C3:B9,VP10:47u;R:R4:A10,GN10:10k;C:C4:C10,C18:10n;W:W3:A19,GN19:black;P:P1:D19,D21,D18:100k:1,A;W:W4:C21,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Amp Tone TMB",
            pots: ["BASS", "MID", "TREBLE", "LEVEL"],
            defaults: [0.55, 0.50, 0.60, 0.65],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;R:R3:B2,B6:33k;C:C1:C2,C12:470p;C:C2:C6,C9:22n;C:C3:D6,D10:22n;W:W2:E10,F10:blue;W:W3:J9,GNB9:black;P:P2:G9,G10,G11:25k:2,B;W:W4:H10,H11:yellow;P:P1:B10,B11,B9:250k:1,A;P:P3:D11,D13,D12:250k:3,B;C:C4:C13,C18:100n;R:R1:A20,VP20:10k;R:R2:B20,GN20:10k;C:C0:C20,GN21:10u;R:R4:D18,D20:1M;O:U1:E18,E22,E24:TL072;R:R5:B22,B24:47k;R:R6:F22,F20:6.8k;W:W5:D22,F22:blue;C:C5:G20,GNB20:2.2u;C:C6:C24,C26:1u;W:W6:A27,GN27:black;P:P4:D27,D29,D26:100k:4,A;W:W7:C29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "JFET Valve OD",
            pots: ["DRIVE", "VOL", "TONE", "POT 4"],
            defaults: [0.75, 0.65, 0.60, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:100n;R:R1:A6,GN6:1M;J:J1:E8,E6,E7:J201;R:R2:A8,VP8:12k;R:R3:A7,GN7:1k;C:C2:B7,GN8:22u;C:C3:C8,C11:100n;W:W2:A12,GN12:black;P:P1:B12,B13,B11:100k:1,A;R:R4:D13,D15:10k;R:R5:A15,GN15:1M;J:J2:E17,E15,E16:2N5457;R:R6:A17,VP17:5.6k;R:R7:A16,GN16:1k;C:C4:B16,GN17:10u;C:C5:C17,C21:100n;R:R8:B21,B23:4.7k;W:W3:E23,F23:blue;P:P3:G23,G24,G25:50k:3,B;C:C6:H24,GNB24:22n;W:W4:D23,D26:yellow;W:W5:A27,GN27:black;P:P2:C27,C29,C26:100k:2,A;W:W6:B29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "MOSFET Boost",
            pots: ["CRACKLE", "VOL", "BITE", "POT 4"],
            defaults: [0.75, 0.55, 0.65, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:100n;R:R1:A6,VP6:10M;R:R2:D6,GN6:10M;M:M1:E8,E6,E7:BS170;R:R3:A8,VP8:3.9k;R:R4:A7,GN7:1.5k;W:W2:E7,F7:blue;P:P1:G9,G8,G7:5k:1,C;C:C2:H8,GNB8:10u;C:C3:C8,C14:100n;R:R5:B14,B17:4.7k;W:W4:E17,F17:blue;P:P3:G19,G18,G17:10k:3,C;M:M2:I18,H18,I21:BS170;W:W5:J21,GNB21:black;W:W6:D17,D24:yellow;W:W7:A25,GN25:black;P:P2:C25,C27,C24:100k:2,A;W:W8:B27,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Opto Tremolo",
            pots: ["RATE", "VOL", "DEPTH", "POT 4"],
            defaults: [0.45, 0.70, 0.85, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:100n;R:R1:A6,GN6:1M;J:J1:E8,E6,E7:J201;R:R2:A8,VP8:10k;R:R3:A7,GN7:1k;C:C2:C8,C12:100n;R:R4:B12,B15:22k;V:V1:D15,GN15:OPTO_LFO:1,3;C:C3:C15,C19:100n;R:R5:A19,VP19:470k;R:R6:B19,GN19:100k;Q:Q1:E21,E19,E20:2N5088;R:R7:A21,VP21:10k;R:R8:A20,GN20:1.8k;C:C4:C21,C25:100n;W:W2:A26,GN26:black;P:P2:D26,D28,D25:100k:2,A;W:W3:C28,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Opto Comp",
            pots: ["COMP", "LEVEL", "POT 3", "POT 4"],
            defaults: [0.85, 0.65, 0.50, 0.50],
            dsl: "R:R_v1:A4,VP4:10k;R:R_v2:B4,GN4:10k;C:C0:C4,GN5:10u;X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:100n;R:R1:C6,C8:15k;W:W2:E8,F8:blue;C:C2:D8,D11:100n;R:R2:A11,A4:1M;O:U1:E11,E14,E17:TL072;R:R3:B14,B17:47k;R:R4:C14,C12:4.7k;C:C3:D12,GN12:4.7u;C:C4:D17,D25:1u;W:W3:A26,GN26:black;P:P2:C26,C28,C25:100k:2,A;W:W4:B28,B30:green;X:OUT1:A30,GN30:OUT;W:W5:E17,F17:yellow;C:C5:G17,G19:2.2u;W:W6:J20,GNB20:black;P:P1:H20,H21,H19:10k:1,A;R:R5:G21,G23:220;D:D1:GNB23,I23:1N4148;V:V1:G8,GNB8,H23,GNB23:VTL5C1"
        },
        {
            name: "Klon Centaur",
            pots: ["GAIN", "OUTPUT", "TREBLE", "POT 4"],
            defaults: [0.65, 0.65, 0.60, 0.50],
            dsl: "R:R_v1:A4,VP4:10k;R:R_v2:B4,GN4:10k;C:C0:C4,GN5:10u;W:W_vr:E4,F4:red;X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B7:100n;R:R1:D7,D4:100k;O:U1:E7,E10,E12:TL072;P:P1B:B10,B11,B12:100k:1,B;W:W2:A11,A12:yellow;C:C9:A10,D12:390p;R:R2:C10,C9:4.7k;C:C2:D9,GN9:100n;C:C3:C12,C14:1u;R:R3:D14,D15:1k;D:D1:B15,GN15:1N34A;D:D2:GN16,B16:1N34A;W:W3:C15,C16:purple;C:C5:D16,D19:1u;R:R4:C19,C22:15k;W:W5:C7,F7:blue;C:C4:G7,G9:100n;P:P1A:H9,H10,H11:100k:1,B;W:W6:J11,GNB11:black;C:C8:I10,I19:1u;R:R5:H19,H22:22k;W:W7:F22,D22:blue;W:W9:G4,G21:red;W:W10:F21,D21:red;O:U2:E21,E22,E24:TL072;R:R7:B22,B24:47k;C:C7:C24,C25:1u;R:R8:D25,D26:6.8k;W:W11:E26,F26:blue;P:P3:G26,G27,G28:25k:3,B;C:C6:H27,GNB27:18n;W:W13:A27,GN27:black;P:P2:B27,B29,B26:100k:2,A;W:W14:C29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Bluesbreaker",
            pots: ["GAIN", "VOL", "TONE", "POT 4"],
            defaults: [0.70, 0.65, 0.60, 0.50],
            dsl: "R:R_v1:A4,VP4:10k;R:R_v2:B4,GN4:10k;C:C0:C4,GN5:10u;X:IN1:A1,GN1:IN;W:W1:B1,A2:orange;C:C1:B2,B6:10n;R:R1:D6,D4:1M;O:U1:E6,E8,E10:TL072;R:R2:B8,B10:22k;R:R3:C8,C7:10k;C:C2:D7,GN7:100n;R:R4:D10,D12:10k;O:U2:E12,E14,E19:TL072;R:R5:C14,C13:3.3k;C:C3:D13,GN13:100n;R:R6:A14,A15:10k;P:P1:B15,B17,B19:100k:1,A;W:W2:A17,A19:yellow;W:W3:D14,F14:blue;W:W4:D19,F19:blue;D:D1:G14,G16:1N4148;D:D2:H16,H19:1N4148;D:D3:I19,I17:1N4148;D:D4:J17,J14:1N4148;C:C4:H14,G19:100p;C:C5:C19,C21:100n;R:R7:B21,B23:10k;W:W5:E23,F23:blue;P:P3:G23,G24,G25:25k:3,B;C:C6:H24,GNB24:22n;W:W6:D23,D26:yellow;W:W7:A27,GN27:black;P:P2:C27,C29,C26:100k:2,A;W:W8:B29,B30:green;X:OUT1:A30,GN30:OUT"
        },
        {
            name: "Blank Board",
            pots: ["POT 1", "POT 2", "POT 3", "POT 4"],
            defaults: [0.50, 0.50, 0.50, 0.50],
            dsl: "X:IN1:A1,GN1:IN;W:W1:B1,B30:orange;X:OUT1:A30,GN30:OUT"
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
        V: { val: "VTL5C1", pins: 4, extra: "1,3", prompts: ["LDR 1 hole", "LDR 2 hole", "LED+ hole", "LED- hole"] }
    };

    // Geometry for 30-column breadboard (viewBox 820 x 278)
    const COL_START_X = 60;
    const COL_STEP_X = 25;
    const ROW_Y = {
        VP: 26, GN: 42,
        A: 72, B: 88, C: 104, D: 120, E: 136,
        F: 164, G: 180, H: 196, I: 212, J: 228,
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
        return (r <= "E" ? "T" : "B") + c;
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
                const opt = document.createElement("option");
                opt.value = o; opt.textContent = o;
                if (o === cur) opt.selected = true;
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
            box.appendChild(makeSel(["1N4148", "1N914", "1N34A", "LED_RED", "LED_GRN", "BAT41", "1N4001"], st.toolVal, v => { st.toolVal = v; }));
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

        const tag = document.createElement("span");
        tag.className = "bb-insp-tag";
        tag.textContent = c.id + " (" + (c.type === "X" ? "Jack" : c.type) + ")";
        insp.appendChild(tag);

        const pins = document.createElement("span");
        pins.className = "bb-insp-pins";
        if (c.type === "X" && c.pins.length >= 2) {
            pins.textContent = "[Tip:" + c.pins[0] + " · Gnd:" + c.pins[1] + "]";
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
        } else if (c.type === "D" || c.type === "Q" || c.type === "J" || c.type === "M" || c.type === "O" || c.type === "W" || c.type === "X") {
            const listMap = {
                D: ["1N4148", "1N914", "1N34A", "LED_RED", "LED_GRN", "BAT41", "1N4001"],
                Q: ["2N5088", "BC108", "2N3904", "2N2222", "AC128", "2N3906", "MPSA18"],
                J: ["J201", "2N5457", "MPF102", "2N5485"],
                M: ["BS170", "2N7000", "IRF510"],
                O: ["TL072", "LM308", "JRC4558", "LM741", "NE5532"],
                W: Object.keys(WIRE_COLORS),
                X: ["IN", "OUT"]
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
            const needExtra = (st.tool === "P") || (st.tool === "V" && st.toolVal === "OPTO_LFO");
            const newComp = {
                type: st.tool,
                id: nextIdFor(st.tool, st.toolVal),
                pins: st.pendingPins.slice(),
                val: st.toolVal,
                extra: needExtra ? st.toolExtra : ""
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
                const bodyCol = comp.val === "1N34A" ? "#f59e0b" : (comp.val === "1N4001" ? "#1e293b" : "#ea580c");
                const bandCol = comp.val === "1N4001" ? "#e2e8f0" : "#111827";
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

        // Row labels A..J
        ["A", "B", "C", "D", "E", "F", "G", "H", "I", "J"].forEach(r => {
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
            ["VP", "GN", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "GNB", "VPB"].forEach(r => {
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
                    if (TOOL_DEFAULTS[t].extra) st.toolExtra = TOOL_DEFAULTS[t].extra;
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
