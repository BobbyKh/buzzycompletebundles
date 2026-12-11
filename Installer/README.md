# Windows Bundle Installer

`BuzzyBeatBundle.iss` packages the verified Windows x64 Release VST3 bundles into one EXE installer.

The installer places products in the standard shared VST3 directory:

`C:\Program Files\Common Files\VST3`

Build with Inno Setup 6 or newer after building the Release artifacts into `D:\BuzzyBeatAllRelease`:

```powershell
ISCC.exe Installer\BuzzyBeatBundle.iss
```

The generated installer is written to `D:\BuzzyBeatInstallers`. Buzzy Tune is included as a safe groundwork plugin and is not currently an automatic pitch-correction product; this is stated in the installed documentation.
