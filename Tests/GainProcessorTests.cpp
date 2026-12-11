#include "../Source/PluginProcessor.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

namespace
{
void require (bool condition, const char* message)
{
    if (! condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        std::exit (1);
    }
}

void testGainAndBypass()
{
    BuzzyGainAudioProcessor processor;
    processor.prepareToPlay (48000.0, 64);
    juce::AudioBuffer<float> buffer (2, 64);
    buffer.clear();
    buffer.setSample (0, 0, 1.0f);
    buffer.setSample (1, 0, 1.0f);
    processor.parameters.getParameter ("gain")->setValueNotifyingHost (1.0f);
    require (processor.parameters.getRawParameterValue ("gain")->load() > 23.9f,
             "gain parameter should reach +24 dB");
    juce::MidiBuffer midi;
    for (int block = 0; block < 20; ++block)
        processor.processBlock (buffer, midi);
    require (buffer.getSample (0, 0) > 1.0f, "positive gain should increase the signal");

    processor.parameters.getParameter ("bypass")->setValueNotifyingHost (1.0f);
    for (int block = 0; block < 20; ++block)
    {
        buffer.clear();
        buffer.setSample (0, 0, 0.5f);
        processor.processBlock (buffer, midi);
    }
    require (std::abs (buffer.getSample (0, 0) - 0.5f) < 0.02f, "bypass should preserve the signal");
}

void testStateRoundTrip()
{
    BuzzyGainAudioProcessor source;
    source.parameters.getParameter ("gain")->setValueNotifyingHost (0.75f);
    const auto expectedGain = source.parameters.getRawParameterValue ("gain")->load();
    juce::MemoryBlock state;
    source.getStateInformation (state);
    BuzzyGainAudioProcessor restored;
    restored.setStateInformation (state.getData(), static_cast<int> (state.getSize()));
    require (std::abs (restored.parameters.getRawParameterValue ("gain")->load() - expectedGain) < 0.001f,
             "state should restore parameter values");
}

void benchmark()
{
    BuzzyGainAudioProcessor processor;
    processor.prepareToPlay (48000.0, 256);
    juce::AudioBuffer<float> buffer (2, 256);
    juce::MidiBuffer midi;
    const auto start = juce::Time::getHighResolutionTicks();
    constexpr int blocks = 10000;
    for (int i = 0; i < blocks; ++i)
        processor.processBlock (buffer, midi);
    const auto elapsed = juce::Time::highResolutionTicksToSeconds (juce::Time::getHighResolutionTicks() - start);
    std::cout << "Benchmark: " << blocks << " blocks in " << elapsed << " seconds\n";
}
}

int main (int argc, char**)
{
    juce::ScopedJuceInitialiser_GUI juceInitialiser;
    testGainAndBypass();
    testStateRoundTrip();
    if (argc > 1 && juce::String (juce::SystemStats::getEnvironmentVariable ("BUZZY_BENCHMARK", "")) == "1")
        benchmark();
    std::cout << "All Buzzy Gain tests passed.\n";
    return 0;
}
