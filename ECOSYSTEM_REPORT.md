# Ecosystem Report

## Release Build

The current Release configuration builds seven VST3 targets on Windows x64:

- Buzzy Gain
- Buzzy Echo
- Buzzy Space
- Buzzy EQ
- Buzzy Dynamics
- Buzzy Tune groundwork
- Buzzy Complete

CTest passes `7/7` with MSVC 19.44.35230, CMake 3.31.8, Ninja, Windows SDK 10.0.19041, and JUCE 8.0.4.

## Important Boundary

Buzzy Tune intentionally does not alter audio. Its parameter, state, editor, layout, and bypass groundwork are verified, but a real-time pitch detector, note quantiser, phase-coherent pitch shifter, latency reporting, and artifact validation are not implemented. It must not be marketed as automatic pitch correction until those components pass dedicated tests.

## Remaining Release Work

- Implement and validate the Buzzy Tune DSP engine.
- Run pluginval and DAW smoke tests for all products.
- Add factory presets, Release CPU/memory/latency reports, installers, signing, and notarisation workflows.
