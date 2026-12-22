# FilthyRich

> A distortion plugin built for control, clarity, and real understanding of your sound.

Hey! **FilthyRich** is a passion project born out of pure curiosity. I wanted to build a distortion plugin that goes beyond slapping a single "magic" knob on a track—something that pulls you closer to the core of your sound instead of hiding the process behind a black box.

This project is about building real intuition, session after session. For me as the developer learning how distortion truly behaves under the hood, and for you as a producer who wants more control and a deeper understanding of what happens to your sound. No gimmicks, just honest feedback and a tactile space to shape sound with intent.

**More control, more understanding of your sound. Better Productions.**

**[Visit the FilthyRich page](https://joeymondeel.github.io/FilthyRich/)** &middot; **[Download latest macOS build (Actions)](https://github.com/joeymondeel/FilthyRich/actions)**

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

1. Download **`FilthyRich-macOS`** from the latest green workflow run under **[GitHub Actions → Artifacts](https://github.com/joeymondeel/FilthyRich/actions)** (or build it yourself below).
2. Unzip and copy the plugin bundles into:
   - **VST3:** `~/Library/Audio/Plug-Ins/VST3/FilthyRich.vst3`
   - **AU:** `~/Library/Audio/Plug-Ins/Components/FilthyRich.component`
3. Rescan plugins in your DAW.

> **macOS Gatekeeper:** Because this build is not yet signed & notarized with an Apple Developer ID, macOS may block it the first time. Either approve it in **System Settings → Privacy & Security**, or remove the quarantine flag in Terminal:
> ```bash
> xattr -cr ~/Library/Audio/Plug-Ins/VST3/FilthyRich.vst3
> ```

---

<details>
<summary><strong>For developers: Build from source &amp; run tests</strong></summary>

<br />

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, Git.

```bash
git clone https://github.com/joeymondeel/FilthyRich.git
cd FilthyRich
git clone --depth 1 https://github.com/juce-framework/JUCE.git

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target FilthyRich_VST3 FilthyRich_AU FilthyRichTests -j
ctest --test-dir build --output-on-failure
```

To build a **Universal Binary** (Apple Silicon + Intel) for sharing with other producers:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --target FilthyRich_VST3 FilthyRich_AU -j
```

</details>

---

## License

Released under the [MIT License](LICENSE).
