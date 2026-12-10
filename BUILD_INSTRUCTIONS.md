# Build Instructions

Required: CMake 3.22 or newer, a C++17 compiler, JUCE 8.0.4, and platform SDKs. Configure with `-DJUCE_DIR=<checkout>` and `-DBUZZY_FETCH_JUCE=OFF` for a reproducible local dependency. Build Release, run CTest, then run pluginval against the generated VST3 bundle.
