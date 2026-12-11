cmake_minimum_required(VERSION 3.22)
project(BuzzyBeat VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUZZY_FETCH_JUCE "Download JUCE when JUCE_DIR is not supplied" ON)
set(JUCE_DIR "" CACHE PATH "Path to a JUCE checkout")
option(BUZZY_FETCH_SIGNALSMITH "Download Signalsmith Stretch for Buzzy Tune" ON)
option(BUZZY_FETCH_DAISYSP "Download DaisySP for Buzzy Complete saturation" ON)

if (JUCE_DIR)
    add_subdirectory("${JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")
elseif (BUZZY_FETCH_JUCE)
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
else()
    message(FATAL_ERROR "Set JUCE_DIR to a JUCE checkout or enable BUZZY_FETCH_JUCE")
endif()

if (BUZZY_FETCH_SIGNALSMITH)
    include(FetchContent)
    FetchContent_Declare(
        signalsmith-stretch
        GIT_REPOSITORY https://github.com/Signalsmith-Audio/signalsmith-stretch.git
        GIT_TAG 1.4.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(signalsmith-stretch)
endif()

if (BUZZY_FETCH_DAISYSP)
    include(FetchContent)
    FetchContent_Declare(
        DaisySP
        GIT_REPOSITORY https://github.com/daisyaudio/DaisySP.git
        GIT_TAG a0494a3adb67f549e18dfd71a35fa656f65b38b6
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(DaisySP)
endif()


add_subdirectory(Core)

juce_add_plugin(BuzzyGain
    COMPANY_NAME "Buzzy Beat Music Studio"
    BUNDLE_ID com.buzzybeat.buzzygain
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE BzBt
    PLUGIN_CODE BzGn
    FORMATS VST3 AU
    PRODUCT_NAME "Buzzy Gain"
)

target_sources(BuzzyGain PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_include_directories(BuzzyGain PRIVATE Source)
target_link_libraries(BuzzyGain PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyGain PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

juce_add_plugin(BuzzyEcho
    COMPANY_NAME "Buzzy Beat Music Studio"
    BUNDLE_ID com.buzzybeat.buzzyecho
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE BzBt
    PLUGIN_CODE BzEc
    FORMATS VST3 AU
    PRODUCT_NAME "Buzzy Echo"
)

target_sources(BuzzyEcho PRIVATE
    Source/EchoProcessor.cpp
    Source/EchoProcessor.h
    Source/EchoEditor.cpp
    Source/EchoEditor.h
)

target_include_directories(BuzzyEcho PRIVATE Source)
target_link_libraries(BuzzyEcho PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzyEcho PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

juce_add_plugin(BuzzySpace
    COMPANY_NAME "Buzzy Beat Music Studio"
    BUNDLE_ID com.buzzybeat.buzzyspace
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE BzBt
    PLUGIN_CODE BzSp
    FORMATS VST3 AU
    PRODUCT_NAME "Buzzy Space"
)

target_sources(BuzzySpace PRIVATE
    Source/SpaceProcessor.cpp
    Source/SpaceProcessor.h
    Source/SpaceEditor.cpp
    Source/SpaceEditor.h
)

target_include_directories(BuzzySpace PRIVATE Source)
target_link_libraries(BuzzySpace PRIVATE BuzzyCore juce::juce_audio_utils)
target_compile_definitions(BuzzySpace PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

function (buzzy_add_plugin target code product)
    juce_add_plugin(${target}
        COMPANY_NAME "Buzzy Beat Music Studio"
        BUNDLE_ID com.buzzybeat.${target}
        IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE PLUGIN_MANUFACTURER_CODE BzBt PLUGIN_CODE ${code}
        FORMATS VST3 AU PRODUCT_NAME "${product}")
    target_sources(${target} PRIVATE ${ARGN})
    target_include_directories(${target} PRIVATE Source)
    target_link_libraries(${target} PRIVATE BuzzyCore juce::juce_audio_utils)
    target_compile_definitions(${target} PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
endfunction()

buzzy_add_plugin(BuzzyEQ BzEq "Buzzy EQ" Source/EQProcessor.cpp Source/EQProcessor.h Source/EQEditor.cpp Source/EQEditor.h)
buzzy_add_plugin(BuzzyDynamics BzDy "Buzzy Dynamics" Source/DynamicsProcessor.cpp Source/DynamicsProcessor.h Source/DynamicsEditor.cpp Source/DynamicsEditor.h)
buzzy_add_plugin(BuzzyTune BzTu "Buzzy Tune" Source/TuneProcessor.cpp Source/TuneProcessor.h Source/TuneEditor.cpp Source/TuneEditor.h)
if (TARGET signalsmith-stretch)
    target_link_libraries(BuzzyTune PRIVATE signalsmith-stretch)
endif()
buzzy_add_plugin(BuzzyComplete BzCp "Buzzy Complete" Source/CompleteProcessor.cpp Source/CompleteProcessor.h Source/CompleteEditor.cpp Source/CompleteEditor.h)
if (TARGET DaisySP)
    target_compile_definitions(DaisySP PUBLIC _USE_MATH_DEFINES)
    target_link_libraries(BuzzyComplete PRIVATE DaisySP)
endif()

function (buzzy_add_utility target code product mode)
    buzzy_add_plugin(${target} ${code} "${product}" Source/UtilityProcessor.cpp Source/UtilityProcessor.h Source/UtilityEditor.h)
    target_compile_definitions(${target} PRIVATE BUZZY_UTILITY_MODE=${mode})
endfunction()

buzzy_add_utility(BuzzyDeEsser BzDs "Buzzy De-Esser" 1)
buzzy_add_utility(BuzzyNoiseReduction BzNr "Buzzy Noise Reduction" 2)
buzzy_add_utility(BuzzyLimiter BzLm "Buzzy Limiter" 3)
buzzy_add_utility(BuzzySaturator BzSa "Buzzy Saturator" 4)
buzzy_add_utility(BuzzyStereoShaper BzSh "Buzzy Stereo Shaper" 5)

enable_testing()
add_subdirectory(Tests)
