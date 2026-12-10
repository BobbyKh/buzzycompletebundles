# Agent Guidance

- Keep all audio processing real-time safe: no allocation, file I/O, blocking locks, or logging in `processBlock`.
- Keep shared styling in `Core/include/BuzzyCore`; products must not introduce competing palettes.
- Visual updates must remain outside the audio callback and default to 30 FPS or less.
- Use stable parameter identifiers once a plugin is released.
- Do not claim a build, plugin validation run, benchmark, or compatibility result unless it was executed.
