# Windows Bundle Installer

`BuzzyBeatBundle.iss` packages the verified Windows x64 Release VST3 bundles into one EXE installer.

The installer places products in the standard shared VST3 directory:

`C:\Program Files\Common Files\VST3`

Build with Inno Setup 6 or newer after building the Release artifacts into `build-msvc`:

```powershell
ISCC.exe Installer\BuzzyBeatBundle.iss
```

The installer source defaults to the repository's `build-msvc` directory. Override `ReleaseRoot` when packaging from another build directory. Buzzy Tune is included as an initial correction engine and remains subject to the validation limits documented in the installed documentation.
