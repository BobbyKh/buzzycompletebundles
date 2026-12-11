# Buzzy Beat Music Studio

Phase 1 establishes **Buzzy Core** and the first product, **Buzzy Gain**, under the display brand **BUZZY BEATS**.

Product position: **More Sound. Less CPU.**

## Current Scope

- Buzzy Gain, Echo, Space, EQ, Dynamics, Tune, and Complete VST3/AU targets.
- Buzzy Tune contains an initial monophonic correction engine. It still requires host, latency, and artifact validation before commercial pitch-correction claims; see `TUNE_BLOCKER.md`.
- Native JUCE C++17 VST3/AU plugin target.
- Audio-safe gain processing with 20 ms smoothing and bypass.
- Stable `gain` and `bypass` parameter IDs with APVTS state persistence.
- Shared Buzzy Core colour tokens, rotary knob, and input/output meters.
- 30 FPS editor meter refresh, independent from the audio callback.
- CTest-based DSP/state tests and an opt-in benchmark.

## Build

Install CMake 3.22+, a C++17 compiler, and JUCE 8.0.4. With a local JUCE checkout:

```powershell
cmake -S . -B build -DJUCE_DIR=C:/path/to/JUCE -DBUZZY_FETCH_JUCE=OFF
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

If network access is approved, the default configuration downloads JUCE through CMake FetchContent. For reproducible builds, provide a local JUCE checkout with `-DBUZZY_FETCH_JUCE=OFF`.

## Repository Layout

- `Core/`: shared Buzzy Core design system and UI primitives.
- `Source/`: product processors and editors.
- `Tests/`: processor tests and benchmark utility.
- `docs/`: engineering and release documentation.
