# Analog Breadboard LV2 (MODEP / MOD Audio Compatible)

![Screenshot of the plugin in MODEP](Screenshot.png)

By **Andrew Enyart** · [github.com/arenyart/breadboard-lv2](https://github.com/arenyart/breadboard-lv2)

An interactive **solderless electronics breadboard** LV2 audio plugin with a real-time **SPICE / Modified Nodal Analysis (MNA)** analog circuit simulator and custom **MODEP (`mod-ui`)** interactive workbench GUI.

Plug resistors, capacitors, inductors, silicon/germanium/LED/Schottky/Zener diodes, NPN & PNP BJTs, JFETs, MOSFETs, op-amps, OTAs (`CA3080`/`LM13700`), optocouplers/vactrols, analog delay & BBD chips (`PT2399`/`MN3005`), audio transformers, starved-plate vacuum triodes (`12AU7`/`12AX7`/`6418`), SPDT toggle switches, potentiometers (including dual-gang pots), audio jacks, and jumper wires onto a 30-column breadboard and hear the real electrical circuit process your guitar in real time!

---

## Included Guitar Pedal Presets (30)

| # | Pedal Circuit | Key Components | Knobs |
|---|---|---|---|
| **01** | **Bazz Fuss** | `2N5088` NPN, `1N914` feedback diode, 4.7µF / 100nF caps, 10k load | Pot 1: Drive · Pot 2: Volume |
| **02** | **Silicon Fuzz Face** | 2× `BC108` NPN direct-coupled fuzz, 22µF emitter bypass, 100k feedback | Pot 1: Fuzz (Rev Log) · Pot 2: Volume · Pot 3: Bias |
| **03** | **Germanium Fuzz Face** | 2× `AC128` PNP Ge (soft Ge knees + collector-base leakage) | Pot 1: Fuzz · Pot 2: Volume · Pot 3: Bias |
| **04** | **Electra Distortion** | `2N3904` self-biased overdrive + asymmetric `1N4148` & `1N34A` clipping diodes + tone | Pot 1: Drive · Pot 2: Volume · Pot 3: Tone |
| **05** | **LPB-1 Power Booster** | `2N5088` common-emitter boost (430k/43k divider, 10k/390Ω) | Pot 1: Boost |
| **06** | **Op-Amp Overdrive** | `TL072` single-supply op-amp + anti-parallel `1N4148` feedback diodes + tone | Pot 1: Drive · Pot 2: Level · Pot 3: Tone |
| **07** | **ProCo RAT** | `LM308` op-amp, dual `47Ω`/`560Ω` gain legs, `1N914` hard clip to ground, classic Filter | Pot 1: Distort · Pot 2: Volume · Pot 3: Filter |
| **08** | **Big Muff Pi** | 3× `2N5088` sustain + feedback `1N4148` clipping + iconic mid-scoop Tone stack | Pot 1: Sustain · Pot 2: Volume · Pot 3: Tone |
| **09** | **Crybaby Inductor Wah** | `500mH` inductor + `2N3904` Miller-effect active resonant sweep (MIDI/expression mappable!) | Pot 1: Wah · Pot 2: Volume · Pot 3: Q Res |
| **10** | **Green Ringer Octave-Up** | `2N5088` phase splitter + matched `1N34A` Ge full-wave frequency doubler + Mix | Pot 1: Drive · Pot 2: Volume · Pot 3: Oct Mix |
| **11** | **Dallas Rangemaster** | `AC128` PNP Germanium treble booster with continuous Treble → Full-Range control | Pot 1: Boost · Pot 3: Range |
| **12** | **3-Band Amp Tone Stack** | Classic Fender/Marshall passive Bass/Mid/Treble EQ + `TL072` makeup preamp | Pot 1: Bass · Pot 2: Mid · Pot 3: Treble · Pot 4: Level |
| **13** | **JFET Valve Overdrive** | Cascaded `J201` + `2N5457` common-source JFET amp stages with tube-like soft triode saturation + tone | Pot 1: Drive · Pot 2: Volume · Pot 3: Tone |
| **14** | **MOSFET Boost / OD** | `BS170` Super Hard-On style boost ("Crackle" source-gain control) + diode-wired `BS170` asymmetric Bite | Pot 1: Crackle · Pot 2: Volume · Pot 3: Bite |
| **15** | **Optical Tremolo** | `J201` JFET input buffer + `OPTO_LFO` CdS optical vactrol shunt divider with organic asymmetric swell | Pot 1: Rate · Pot 2: Volume · Pot 3: Depth |
| **16** | **Optical Compressor** | `TL072` gain stage + `VTL5C1` 4-pin LED/CdS optocoupler optical feedback sidechain | Pot 1: Comp · Pot 2: Level |
| **17** | **Klon Centaur** | True dual-gang Gain (`P1A` + `P1B`) blending clean boost & `TL072` + `1N34A` Ge hard-clip into inverting `TL072` summer + Treble | Pot 1: Gain · Pot 2: Output · Pot 3: Treble |
| **18** | **Marshall Bluesbreaker** | Cascaded twin `TL072` stages with 4 series-paired `1N4148` soft-clipping diodes (`±1.3V` JTM45-style headroom) + Tone | Pot 1: Gain · Pot 2: Volume · Pot 3: Tone |
| **19** | **Ibanez Tube Screamer (TS808)** | `JRC4558` non-inverting soft clipper (`1N914` feedback) with classic 720Hz mid-hump + active `JRC4558` Tone | Pot 1: Drive · Pot 2: Level · Pot 3: Tone |
| **20** | **Harmonic Percolator** | Complementary `AC128` PNP Ge + `2N3904` NPN Si direct-coupled fuzz with `S1` SPDT diode clipping toggle | Pot 1: Harmonics · Pot 2: Balance · Pot 4: Clip Sw |
| **21** | **Tone Bender MkII** | Iconic 3-transistor `AC128` PNP Germanium fuzz with singing violin sustain and woolly vintage bloom | Pot 1: Attack · Pot 2: Level · Pot 3: Bias |
| **22** | **Colorsound Power Boost** | 3× `BC108` Silicon boost/overdrive driving an active Baxandall Bass & Treble EQ | Pot 1: Gain · Pot 2: Volume · Pot 3: Bass · Pot 4: Treble |
| **23** | **Uni-Vibe Optical Phaser** | Twin `TL072` optical all-pass phase stages (`OPTO_LFO`) + `S1` SPDT Chorus / Vibrato switch | Pot 1: Speed · Pot 2: Level · Pot 3: Intensity · Pot 4: Ch/Vib |
| **24** | **Optical Auto-Wah** | Mutron-style `TL072` MFB resonant bandpass filter swept by a `VTL5C1` envelope detector sidechain | Pot 1: Sens · Pot 2: Level · Pot 3: Range |
| **25** | **Lo-Fi Analog Delay (PT2399)** | `PT2399` bucket-style analog delay with external breadboard feedback loop, dark tone LPF, and wet/dry mix | Pot 1: Time · Pot 2: Repeats · Pot 3: Mix · Pot 4: Tone |
| **26** | **BBD Analog Chorus (MN3005)** | `MN3005` modulated bucket-brigade chorus line mixed with dry signal through a `TL072` summing stage | Pot 1: Rate · Pot 2: Mix · Pot 3: Depth · Pot 4: Tone |
| **27** | **Tycobrahe Octavia** | `2N5088` driver → `XFMR_CT` center-tapped audio transformer → dual `1N34A` Ge full-wave octave doubler → `2N5088` | Pot 1: Boost · Pot 2: Level |
| **28** | **MXR Dyna Comp (OTA)** | `CA3080` operational transconductance amplifier with real 4-pin `Iabc` envelope sidechain compression | Pot 1: Output · Pot 2: Sens |
| **29** | **Valvecaster 9V Tube OD** | Dual cascaded starved-plate `12AU7` vacuum triodes running at 9V–18V with warm even-order tube grit | Pot 1: Gain · Pot 2: Volume · Pot 3: Tone |
| **30** | **Blank Breadboard** | Clean `IN` → `OUT` jumper wire | Build from scratch! |

---

## Analog Physics Engine & Real-Time Performance

The DSP engine (`src/circuit/`) solves the exact electrical circuit on the breadboard at audio rate using **Modified Nodal Analysis (MNA)**:

### Component Models
- **Resistors & Potentiometers**: Linear (`B`), Audio Log (`A`), and Reverse Log (`C`) tapers dynamically bound to LV2 control ports `pot1`–`pot4` (MIDI-mappable & hardware-addressable in MODEP). Multiple pots can share a knob index for authentic **dual-gang** circuits (like the Klon Centaur's clean/overdrive blend).
- **Capacitors & Inductors**: Trapezoidal (bilinear) companion models — energy-conserving with zero artificial damping, pre-charged via DC operating-point analysis (`solveDC`) for click-free circuit edits.
- **Diodes & Zeners** (`1N4148`, `1N914`, `1N34A`, `LED_RED`, `LED_GRN`, `BAT41`, `1N4001`, `Z3V3`, `Z5V1`): Full Shockley exponential equation with SPICE `pnjlim` junction limiting plus reverse Zener avalanche breakdown for asymmetric fuzz/overdrive clipping.
- **BJT Transistors** (`2N3904`, `2N5088`, `BC108`, `2N2222`, `AC128` PNP Ge, `2N3906` PNP Si, `MPSA18`): Full Ebers-Moll nonlinear NPN/PNP model with Germanium collector-base leakage ($I_{CBO}$).
- **JFET Transistors** (`J201`, `2N5457`, `MPF102`, `2N5485`): N-channel Shichman-Hodges triode/saturation model with channel-length modulation and gate-channel p-n junction diodes for authentic tube-like soft clipping.
- **MOSFET Transistors** (`BS170`, `2N7000`, `IRF510`): N-channel enhancement Shichman-Hodges model with intrinsic source-drain body diode (supports both common-source boost stages and diode-wired asymmetric MOSFET clippers).
- **Op-Amps** (`TL072`, `LM308`, `JRC4558`, `LM741`, `NE5532`): Single-supply rail-clamped op-amp model powered by the adjustable **Supply Voltage (`vcc`, 3V–18V)** knob — dial down to 4–5V for dying-battery velcro fuzz sag!
- **OTAs** (`CA3080`, `LM13700`): Operational Transconductance Amplifiers with `tanh` differential stage controlled either by a real 4-pin `Iabc` bias current pin (e.g. MXR Dyna Comp sidechain) or a 3-pin knob-controlled bias.
- **Vactrols / Optocouplers** (`VTL5C1`, `VTL5C3`, `OPTO_LFO`): 4-pin galvanically isolated LED + CdS LDR optocouplers with asymmetric optical attack/decay inertia (for optical compressors & auto-wah), plus a 2-pin LFO-driven `OPTO_LFO` optical cell (for optical tremolo & Uni-Vibe).
- **Analog Delay & BBD ICs** (`PT2399`, `MN3005`): Bucket-style circular delay line with soft analog compander saturation, 2-pole anti-aliasing filter, and LFO modulation — wired directly into external breadboard feedback, tone, and mix networks.
- **Audio Transformers** (`XFMR_1_1`, `XFMR_1_2`, `XFMR_CT`): Galvanically isolated audio transformers with trapezoidal magnetizing inductance (`Lm`), winding resistance, and optional center-tapped split secondary (`XFMR_CT`, as used in the Tycobrahe Octavia).
- **Starved-Plate Vacuum Triodes** (`12AU7`, `12AX7`, `6418`): $C^\infty$ smooth Koren-style vacuum triode plate model + grid conduction diode, calibrated for low-voltage 9V–18V starved-plate pedal operation.
- **SPDT Toggle Switches** (`S`): Low-resistance (`0.1Ω` closed / `10MΩ` open) Single-Pole Double-Throw switches selectable manually (`A`/`B`) or dynamically bound to a knob (`pot1`–`pot4`) for clipping selectors and Chorus/Vibrato toggles.

### Fast Solver & Raspberry Pi / MODEP Optimizations
Designed to run even large multi-stage circuits (Big Muff Pi, Klon Centaur, Bluesbreaker, Auto-Wah, Valvecaster) smoothly without xruns on Raspberry Pi 4 / Pi 400:
- **Exact Schur Complement Reduction**: Eliminates purely linear internal nodes at compile/pot-change time, shrinking the per-sample nonlinear Newton-Raphson matrix to only the active nonlinear port nodes.
- **Cached-LU Quasi-Newton Solver**: Uses flat-permuted LU factorization reuse with 1st-order linear extrapolation warm-starting to converge in minimal iterations per sample.
- **Fast Inline Transcendentals**: Zero-`libm` IEEE-754 `fastExp` and `fastTanh` helpers (< 6e-9 relative error) with `-fno-math-errno -fno-trapping-math`.
- **Selectable Oversampling (`OS: 1x / 2x / 4x`)**: Built right onto the pedal faceplate and exposed as an LV2 control port (`oversample`), defaulting to `2x (Balanced)` — drop to `1x (Low CPU)` for ultra-low latency on complex custom boards or bump to `4x (HQ)` for maximum anti-aliasing on high-gain fuzzes.
- **Real-Time Safe Editing & Persistence**: Circuit edits from the MOD GUI are sent via LV2 `patch:Set` (`atom:String`), compiled off the audio thread using `LV2_Worker_Schedule`, and smoothly crossfaded (128 samples) with zero clicks or xruns. Custom breadboards persist in MODEP pedalboards and snapshots via `LV2_State`.

---

## Pedal Controls & LV2 Ports

- **Pedal Circuit (`preset`)**: Select any of the 30 built-in pedals (automatically updates knob labels and default positions).
- **Pot 1 – Pot 4 (`pot1`–`pot4`)**: Context-labeled pedal knobs bound to potentiometers, SPDT switches, OTAs, `OPTO_LFO` cells, and Delay/BBD chips on the board.
- **Input Trim (`input_level`, -24 to +24 dB)** & **Output Level (`output_level`, -24 to +24 dB)**: Match hot humbuckers, single coils, or line-level signals.
- **Supply Voltage (`vcc`, 3.0V – 18.0V)**: Starve pedals for sag/velcro fuzz or run at 18V for extra clean headroom (also shifts starved-plate tube headroom!).
- **Oversampling (`oversample`)**: `1x (Low CPU)`, `2x (Balanced)`, `4x (HQ)`.
- **Interactive MOD GUI Workbench**: Click to place/move/edit/delete components, drag jumper wires, inspect values, and view live circuit status (`OK`, `Open Path`, `Shorted Rail`) and active node count.

---

## Building & Installing on MODEP (Raspberry Pi / Pi 400)

Check your Pi's architecture first with `uname -m` (Patchbox OS Bullseye is often 32-bit `armv7l`/`armhf`; Bookworm/64-bit Pi OS is `aarch64`):

### Option A: Use a Pre-Cross-Compiled Bundle (`aarch64` or `armhf`)

Both cross-compiled bundles require only `GLIBC <= 2.29` and `GLIBCXX <= 3.4.21` (compatible with Raspberry Pi OS / Patchbox OS Bullseye, Bookworm, and newer).

```bash
# On 64-bit Raspberry Pi OS / Patchbox OS (uname -m == aarch64):
sudo rm -rf /var/modep/lv2/breadboard.lv2
sudo cp -r build/aarch64/breadboard.lv2 /var/modep/lv2/

# On 32-bit Raspberry Pi OS / Patchbox OS (uname -m == armv7l):
sudo rm -rf /var/modep/lv2/breadboard.lv2
sudo cp -r build/armhf/breadboard.lv2 /var/modep/lv2/

sudo systemctl restart modep-mod-host modep-mod-ui
```

### Option B: Build Natively on Raspberry Pi (Always Matches System glibc)

```bash
sudo apt-get install build-essential pkg-config lv2-dev python3
make
sudo make install LV2DIR=/var/modep/lv2
sudo systemctl restart modep-mod-host modep-mod-ui
```

### Troubleshooting on MODEP
If MODEP reports an error when adding the pedal, check the exact `mod-host` log on your Pi:
```bash
sudo journalctl -u modep-mod-host -n 40 --no-pager
```

---

## Building & Installing on Windows, macOS & Desktop Linux

> **Note on GUI Hosts**: The interactive solderless breadboard UI is a **MOD GUI** (`modgui/`), rendered natively in **MOD Desktop** (macOS/Windows/Linux) and **MODEP**. Standard LV2 DAW hosts (Reaper, Ardour, Carla, etc.) load the full SPICE audio engine with standard plugin controls (all 30 presets, Pot 1–4, Supply Voltage, Oversampling, etc.).

### Windows (64-bit `x86_64`)
A pre-compiled, standalone Windows x64 bundle (`build/win64/breadboard.lv2/breadboard.dll` — depends only on `KERNEL32.dll` and `msvcrt.dll`) is included, or cross-compile from Linux with `make win64`:
- Copy `build/win64/breadboard.lv2` to `C:\Program Files\Common Files\LV2\` (or `%APPDATA%\LV2\`).

### macOS (Universal Apple Silicon `arm64` + Intel `x86_64`)
Bundled LV2 headers (`third_party/lv2/`) mean **zero Homebrew dependencies** — only Apple Command Line Tools (`xcode-select --install`):
```bash
make macos
cp -r build/macos/breadboard.lv2 ~/Library/Audio/Plug-Ins/LV2/
```
You can also download prebuilt **macOS Universal** (`.dylib`), **Windows x64** (`.dll`), **Linux x86_64** (`.so`), and **Raspberry Pi** bundles from the included GitHub Actions workflow (`.github/workflows/build.yml`).

### Desktop Linux (`x86_64`)
```bash
make linux
cp -r build/linux-x86_64/breadboard.lv2 ~/.lv2/
```

### Running Tests

```bash
sudo apt-get install liblilv-dev lilv-utils
make test
```

---

## Breadboard Netlist Format

The breadboard circuit is serialized as a compact, quote-free ASCII string (`;`-delimited) passed via LV2 `patch:Set` (`https://github.com/breadboard-lv2/breadboard#circuit`):

- **Holes** (physical horizontal breadboard, `A` at bottom → `J` at top): Bottom rows `A1..E30` (columns tied vertically), Top rows `F1..J30`, Power rails `VP1..VP30`/`VPB1..VPB30` (`+VCC`), `GN1..GN30`/`GNB1..GNB30` (`GND`).
- **Entries**: `TYPE:ID:PINS:VALUE[:EXTRA]`
  - Wire: `W:W1:I1,J2:orange`
  - Audio Jack (`Tip,Sleeve`, `IN` or `OUT`): `X:IN1:J1,GN1:IN` / `X:OUT1:J30,GN30:OUT` (legacy off-board `IN`/`OUT` hole references remain supported for backward compatibility)
  - Resistor: `R:R1:J11,VP11:10k`
  - Capacitor: `C:C1:C4,C9:4.7u`
  - Inductor: `L:L1:D4,D8:100m`
  - Diode / Zener (`Anode,Cathode`): `D:D1:B11,B9:1N914` (`1N4148`, `1N914`, `1N34A`, `LED_RED`, `LED_GRN`, `BAT41`, `1N4001`, `Z3V3`, `Z5V1`)
  - BJT (`C,B,E`): `Q:Q1:E11,E9,E10:2N5088`
  - JFET (`D,G,S`): `J:J1:E8,E6,E7:J201`
  - MOSFET (`D,G,S`): `M:M1:E8,E6,E7:BS170`
  - Potentiometer (`Lug1,Wiper,Lug3`, `knob#,taper`): `P:P1:D19,D21,D18:100k:2,A`
  - Op-Amp (`+,-,Out`): `O:U1:E8,E12,E15:TL072`
  - Vactrol / Optocoupler:
    - 4-pin LED + LDR (`LDR1,LDR2,LED+,LED-`): `V:V1:G8,GNB8,H23,GNB23:VTL5C1`
    - 2-pin LFO LDR (`LDR1,LDR2`, `rateKnob#,depthKnob#`): `V:V1:D15,GN15:OPTO_LFO:1,3`
  - SPDT Toggle Switch (`Com,ThrowA,ThrowB`, `A|B[:knob#]`): `S:S1:G14,G16,G18:A:4`
  - Analog Delay / BBD (`In,Out`, `timeOrRateKnob[,depthKnob]`): `B:B1:F11,F16:PT2399:1` / `B:B1:F11,F16:MN3005:1,3`
  - OTA (`+In,-In,Out[,Iabc]`, optional `biasKnob#`): `A:A1:F8,F10,F14,E12:CA3080` / `A:A1:F8,F10,F14:LM13700:1`
  - Audio Transformer (`P1,P2,S1,S2` or 5-pin `P1,P2,S1,CT,S2`): `T:T1:F11,F12,F15,F16,F17:XFMR_CT`
  - Starved-Plate Vacuum Triode (`Plate,Grid,Cathode`): `E:E1:F9,F7,F8:12AU7` (`12AU7`, `12AX7`, `6418`)
