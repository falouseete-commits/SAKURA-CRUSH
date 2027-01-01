# SAKURA CRUSH — Windows VST3 bitcrusher

A stereo bitcrusher effect for FL Studio and other VST3 hosts. The UI is an original anime / visual-novel-inspired design drawn in JUCE.

## Controls

- **BIT DEPTH** — 1–16 bit quantization.
- **SAMPLE RATE** — 500–44,100 Hz sample-and-hold reduction.
- **DRIVE** — input saturation before quantization.
- **MIX** — dry/wet blend.
- **OUTPUT** — output level.

## Factory presets

- **DRUM CRUNCH** — punchy, crunchy drums.
- **VOCAL ANIME** — lighter degradation for vocal texture.
- **DIGITAL LEAD** — crunchy synth lead.
- **GLITCH BLOOM** — heavier sample-rate and bit reduction.
- **TOTAL DESTROY** — extreme lo-fi destruction.

Preset values are starting points; adjust MIX and OUTPUT to fit the source.

## Build on Windows

Requirements: Visual Studio 2022 with **Desktop development with C++**, CMake 3.22+, and an internet connection for the first build (JUCE 8.0.6 is downloaded from GitHub).

1. Extract the project folder.
2. Double-click `build-windows.bat` (or run it from a terminal).
3. The VST3 bundle will be under `build\\SakuraCrush_artefacts\\Release\\VST3\\`.
4. Copy the complete `SAKURA CRUSH.vst3` folder to `C:\\Program Files\\Common Files\\VST3`.
5. In FL Studio, open **Options → Manage plugins → Find installed plugins**.

## Build without compiling locally (GitHub Actions)

The repository includes `.github/workflows/build-windows.yml`. Push the project to a GitHub repository, open **Actions → Build SAKURA CRUSH (Windows VST3) → Run workflow**, then download the `SAKURA-CRUSH-Windows-VST3` artifact. Extract the ZIP and copy the `.vst3` folder into the VST3 directory above.

## Notes

This archive contains source code and a Windows build workflow, not a precompiled VST3 binary. The Windows artifact must be produced by running the workflow or building on Windows. The current execution environment cannot access GitHub to fetch JUCE or run a Windows compiler, so a compiled Windows binary has not been verified here.
