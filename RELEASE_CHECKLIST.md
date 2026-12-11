# Release Checklist

- [ ] Configure and build Windows VST3 in Release.
- [ ] Configure and build macOS VST3/AU on supported architectures.
- [ ] Run CTest and pluginval.
- [ ] Run sample-rate, buffer-size, mono/stereo, automation, state, and offline-render tests.
- [ ] Record CPU, latency, memory, and long-duration stability measurements.
- [ ] Review JUCE and all third-party licences.
- [ ] Add factory presets, user documentation, signing, notarisation, and installers.
- [x] Build the Windows bundle installer with Inno Setup.
- [ ] Install/uninstall smoke-test the Windows bundle installer.
- [ ] Code-sign the installer and plugin binaries before commercial distribution.
