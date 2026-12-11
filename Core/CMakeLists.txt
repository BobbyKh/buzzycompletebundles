add_library(BuzzyCore INTERFACE)
target_include_directories(BuzzyCore INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(BuzzyCore INTERFACE juce::juce_audio_utils juce::juce_dsp)
