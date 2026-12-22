# FilthyRich

> A distortion plugin built for control, clarity, and real understanding of your sound.

**More control, more understanding of your sound. Better Productions.**

Hey! **FilthyRich** is a passion project born out of pure curiosity. I wanted to build a distortion plugin that goes beyond slapping a single "magic" knob on a track—something that pulls you closer to the core of your sound instead of hiding the process behind a black box.

This project is about building real intuition, session after session. For me as the developer learning how distortion truly behaves under the hood, and for you as a producer who wants more control and a deeper understanding of what happens to your sound. No gimmicks, just honest feedback and a tactile space to shape sound with intent.

![FilthyRich in FL Studio — Wave Mode](docs/assets/wave-mode.png)

---

## Highlights

- **Interactive CRT Waveform Monitor** — toggle between live **TIME DOMAIN** (`DRY INPUT` vs `SHAPED OUTPUT`) and the real-time **TRANSFER CURVE** with a live operating dot.
- **Honest Gain Staging & Gain Match** — `INPUT` and `OUTPUT` trims in dB paired with smoothed RMS **Gain Match**, so loudness never fools your ears.
- **Continuous Waveshaping Engine**
  - **Drive** — pushes your signal from gentle warmth into thick saturation.
  - **Shape / Fold** — morphs smoothly from soft clip (`tanh`) to hard clip to wavefolding (`sin`).
  - **Bias** — introduces asymmetric offset for even-order tube harmonics (followed by a 20 Hz DC blocker).
  - **Tube / Stage** — blends in a second asymmetric saturation stage in series.
  - **Tone** — 1-pole low-pass filter (`400 Hz – 18 kHz`) to tame harsh highs.
  - **Mix** — parallel dry/wet blend.
- **Tactile Vintage Hardware Interface** — walnut side panels, brushed black aluminum, drive-reactive `12AX7` vacuum tubes, and amber-backlit analog VU meters.
- **Instant Character Presets** — `WARM TAPE`, `TRIODE CRUNCH`, `WAVEFOLD`, and `CLEAN`.

![FilthyRich in FL Studio — Transfer Curve Mode](docs/assets/curve-mode.png)

---

## Install (macOS)

1. Build or download `FilthyRich.vst3` (and optional `FilthyRich.component` for Audio Unit).
2. Copy them into:
   - **VST3:** `~/Library/Audio/Plug-Ins/VST3/`
   - **AU:** `~/Library/Audio/Plug-Ins/Components/`
3. Rescan plugins in your DAW (FL Studio: **Options → Manage plugins → Find installed plugins**).

> **Note:** Local/unsigned builds on macOS may need Gatekeeper approval in **System Settings → Privacy & Security** or `xattr -cr ~/Library/Audio/Plug-Ins/VST3/FilthyRich.vst3`.

---

## Build from Source

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, Git.

```bash
git clone https://github.com/joeymondeel/FilthyRich.git
cd FilthyRich
git clone --depth 1 https://github.com/juce-framework/JUCE.git

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target FilthyRich_VST3 FilthyRich_AU FilthyRichTests -j
```

To build a **Universal Binary** (Apple Silicon + Intel) for sharing with other producers:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --target FilthyRich_VST3 FilthyRich_AU -j
```

---

## Run Tests

The DSP test suite verifies numerical stability, dry pass-through, DC blocking, RMS gain matching, state save/load round-tripping, variable buffer sizes (for FL Studio compatibility), and distinct waveshaper modes:

```bash
ctest --test-dir build --output-on-failure
```

---

## Roadmap

- Oversampling (2× / 4×) to reduce aliasing at extreme drive & wavefold settings
- Pre/post tilt EQ and mid/side option
- Signed & notarized macOS installer (`.pkg`)
- Windows VST3 build via GitHub Actions

---

## License

Released under the [MIT License](LICENSE).
