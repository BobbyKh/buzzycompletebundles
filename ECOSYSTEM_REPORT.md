# Ecosystem Report

## Release Build

The current Release configuration builds seven VST3 targets on Windows x64:

- Buzzy Gain
- Buzzy Echo
- Buzzy Space
- Buzzy EQ
- Buzzy Dynamics
- Buzzy Tune Signalsmith/YIN monophonic correction engine
- Buzzy Complete

CTest passes `7/7` with MSVC 19.44.35230, CMake 3.31.8, Ninja, Windows SDK 10.0.19041, and JUCE 8.0.4.

## Important Boundary

Buzzy Tune uses a bounded YIN detector and Signalsmith Stretch for monophonic pitch, time, formant, and harmony processing. Its target-note quantisation, latency behavior, artifacts, and host behavior still require dedicated offline and DAW validation before it is marketed as a finished automatic pitch-correction product.

## Remaining Release Work

- Implement and validate the Buzzy Tune DSP engine.
- Run pluginval and DAW smoke tests for all products.
- Add factory presets, Release CPU/memory/latency reports, installers, signing, and notarisation workflows.
