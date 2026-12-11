add_executable(BuzzyGainTests
    GainProcessorTests.cpp
    ../Source/PluginProcessor.cpp
    ../Source/PluginEditor.cpp
)
target_include_directories(BuzzyGainTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyGainTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyGainTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyGainTests COMMAND BuzzyGainTests)

add_executable(BuzzyEchoTests
    EchoProcessorTests.cpp
    ../Source/EchoProcessor.cpp
    ../Source/EchoEditor.cpp
)
target_include_directories(BuzzyEchoTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyEchoTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyEchoTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyEchoTests COMMAND BuzzyEchoTests)

add_executable(BuzzySpaceTests
    SpaceProcessorTests.cpp
    ../Source/SpaceProcessor.cpp
    ../Source/SpaceEditor.cpp
)
target_include_directories(BuzzySpaceTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzySpaceTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzySpaceTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzySpaceTests COMMAND BuzzySpaceTests)

add_executable(BuzzyEQTests EQProcessorTests.cpp ../Source/EQProcessor.cpp ../Source/EQEditor.cpp)
target_include_directories(BuzzyEQTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyEQTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyEQTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyEQTests COMMAND BuzzyEQTests)

add_executable(BuzzyDynamicsTests DynamicsProcessorTests.cpp ../Source/DynamicsProcessor.cpp ../Source/DynamicsEditor.cpp)
target_include_directories(BuzzyDynamicsTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyDynamicsTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyDynamicsTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyDynamicsTests COMMAND BuzzyDynamicsTests)

add_executable(BuzzyTuneTests TuneProcessorTests.cpp ../Source/TuneProcessor.cpp ../Source/TuneEditor.cpp)
target_include_directories(BuzzyTuneTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyTuneTests PRIVATE BuzzyCore juce::juce_audio_utils)
if (TARGET signalsmith-stretch)
    target_link_libraries(BuzzyTuneTests PRIVATE signalsmith-stretch)
endif()
target_compile_definitions(BuzzyTuneTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
add_test(NAME BuzzyTuneTests COMMAND BuzzyTuneTests)

add_executable(BuzzyCompleteTests CompleteProcessorTests.cpp ../Source/CompleteProcessor.cpp ../Source/CompleteEditor.cpp)
target_include_directories(BuzzyCompleteTests PRIVATE ../Source ../Core/include)
target_link_libraries(BuzzyCompleteTests PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyCompleteTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
if (TARGET DaisySP)
    target_link_libraries(BuzzyCompleteTests PRIVATE DaisySP)
endif()
add_test(NAME BuzzyCompleteTests COMMAND BuzzyCompleteTests)
