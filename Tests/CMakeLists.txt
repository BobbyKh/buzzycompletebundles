add_executable(BuzzyGainTests
    GainProcessorTests.cpp
    ../Source/PluginProcessor.cpp
    ../Source/PluginEditor.cpp
)
target_include_directories(BuzzyGainTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyGainTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyGainTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyGainTests COMMAND BuzzyGainTests)
