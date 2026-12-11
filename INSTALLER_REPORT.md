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
- Buzzy Tune initial correction engine
- Buzzy Complete

The installer places VST3 bundles under `{commoncf}\VST3`, which resolves to `C:\Program Files\Common Files\VST3` on this Windows installation. It also installs documentation under the Buzzy Beat Music Studio application directory.

## Validation Boundary

Inno Setup 6.7.3 successfully read and compressed all seven verified Release VST3 bundles. A clean install/uninstall smoke test was attempted, but the existing Reaper process had the installed VST3 binaries open and Windows returned access denied while replacing/removing them. Reaper must be closed before repeating that test. Code signing is also not configured. Buzzy Tune remains explicitly documented as an initial correction engine pending host and artifact validation.
