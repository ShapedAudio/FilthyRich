# FilthyRich

> A distortion plugin built for control, clarity, and real understanding of your sound.

Hey! **FilthyRich** is a passion project born out of pure curiosity. I wanted to build a distortion plugin that goes beyond slapping a single "magic" knob on a track—something that pulls you closer to the core of your sound instead of hiding the process behind a black box.

This project is about building real intuition, session after session. For me as the developer learning how distortion truly behaves under the hood, and for you as a producer who wants more control and a deeper understanding of what happens to your sound. No gimmicks, just honest feedback and a tactile space to shape sound with intent.

**More control, more understanding of your sound. Better Productions.**

**[Visit the FilthyRich page](https://shapedaudio.com/FilthyRich/)** &middot; **[Download latest release (macOS & Windows)](https://github.com/ShapedAudio/FilthyRich/releases/latest)**

![FilthyRich v0.3.0 — Transfer Curve Mode](docs/assets/curve-mode.png)

---

## Highlights

- **3-Mode Interactive CRT Monitor** — switch between **CURVE** (default real-time transfer curve with live operating dot), **WAVE** (zero-crossing triggered time-domain oscilloscope), and **SPEC** (1024-pt FFT harmonic spectrum analyzer).
- **Honest Gain Staging & Gain Match** — `INPUT` and `OUTPUT` trims in dB paired with smoothed RMS **Gain Match**, so loudness never fools your ears.
- **Clean Sub Crossover (`< 120 Hz DRY`)** — phase-coherent Linkwitz-Riley 120 Hz split with click-free crossfade so sub fundamentals stay tight while mids and highs saturate.
- **Oversampling (`1X` / `2X` / `4X`)** — selectable polyphase IIR oversampling (default `2X`) with host latency reporting for clean highs under heavy drive and wavefolding.
- **Continuous Waveshaping Engine**
  - **Drive** — pushes your signal from gentle warmth into thick saturation.
  - **Shape / Fold** — morphs smoothly from soft clip (`tanh`) to hard clip to wavefolding (`sin`).
  - **Bias** — introduces asymmetric offset for even-order tube harmonics (followed by a 20 Hz DC blocker).
  - **Tube / Stage** — blends in a second asymmetric saturation stage in series.
  - **Tone** — 1-pole low-pass filter (`400 Hz – 18 kHz`) to tame harsh highs.
  - **Mix** — parallel dry/wet blend.
- **Studio Workflow Polish** — **A / B** compare slots, clickable **POWER** bypass with smooth crossfade, double-click knobs to reset to the active preset default, and **80% / 100% / 120%** UI zoom.
- **Instant Character Presets** — `WARM TAPE`, `TRIODE CRUNCH`, `WAVEFOLD`, and `CLEAN`.

![FilthyRich v0.3.0 — Harmonic Spectrum Mode](docs/assets/spec-mode.png)

---

## Install

Download the latest release from **[GitHub Releases](https://github.com/ShapedAudio/FilthyRich/releases/latest)**:

### macOS (`VST3` & `AU`)
1. Download and unzip **`FilthyRich-macOS.zip`**.
2. Move the plugin bundles into:
   - **VST3:** `~/Library/Audio/Plug-Ins/VST3/FilthyRich.vst3`
   - **AU:** `~/Library/Audio/Plug-Ins/Components/FilthyRich.component`
3. Rescan plugins in your DAW.

> **Why macOS may show a warning on first launch:**  
> This free build isn't signed with a paid Apple Developer account yet, so macOS automatically flags downloaded files as "unverified". To allow it safely:
> 1. Open **Terminal** (⌘ + Space, type `Terminal`, press Enter).
> 2. Paste this command and press Enter:
>    ```bash
>    xattr -cr ~/Library/Audio/Plug-Ins/VST3/FilthyRich.vst3 ~/Library/Audio/Plug-Ins/Components/FilthyRich.component
>    ```
> 3. Reopen your DAW and rescan plugins.

### Windows (`VST3`)
1. Download and unzip **`FilthyRich-Windows.zip`**.
2. Move **`FilthyRich.vst3`** into:
   - `C:\Program Files\Common Files\VST3\FilthyRich.vst3`
3. Rescan plugins in your DAW.

---

<details>
<summary><strong>For developers: Build from source &amp; run tests</strong></summary>

<br />

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, Git.

```bash
git clone https://github.com/ShapedAudio/FilthyRich.git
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

## Built with AI

No secrets here: **FilthyRich** is built transparently with **AI assistance** across DSP implementation, C++/JUCE UI code, automated testing, documentation, and design exploration — guided, tested in real DAW sessions, and directed by a human producer.

---

## License

Released under the [MIT License](LICENSE).
