# Windows Installer Report

## Result

The Windows x64 bundle installer compiled successfully with Inno Setup 6.7.3.

Output:

`D:\BuzzyBeatInstallers\BuzzyBeats-Bundle-0.1.0-Windows-x64.exe`

Installer size: `4,273,015` bytes.

## Included Products

- Buzzy Gain
- Buzzy Echo
- Buzzy Space
- Buzzy EQ
- Buzzy Dynamics
- Buzzy Tune groundwork target
- Buzzy Complete

The installer places VST3 bundles under `{commoncf}\VST3`, which resolves to `C:\Program Files\Common Files\VST3` on this Windows installation. It also installs documentation under the Buzzy Beat Music Studio application directory.

## Validation Boundary

The installer compiler successfully read and compressed all seven verified Release VST3 bundles. The installer has not been executed with an install/uninstall smoke test yet. Code signing is also not configured. Buzzy Tune remains explicitly documented as groundwork rather than automatic pitch correction.
