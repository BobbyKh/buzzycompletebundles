#include "../Source/SpaceProcessor.h"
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

void testReverbProducesWetSignal()
{
    BuzzySpaceAudioProcessor processor;
    processor.prepareToPlay (48000.0, 128);
    processor.parameters.getParameter ("mix")->setValueNotifyingHost (1.0f);
    juce::AudioBuffer<float> buffer (2, 128);
    juce::MidiBuffer midi;
    buffer.clear();
    buffer.setSample (0, 0, 1.0f);
    buffer.setSample (1, 0, 1.0f);
    processor.processBlock (buffer, midi);
    require (processor.outputLevel.load() > 0.0f, "reverb should produce an output signal");
}

void testStateRoundTrip()
{
    BuzzySpaceAudioProcessor source;
    source.parameters.getParameter ("room_size")->setValueNotifyingHost (0.8f);
    const auto expected = source.parameters.getRawParameterValue ("room_size")->load();
    juce::MemoryBlock state;
    source.getStateInformation (state);
    BuzzySpaceAudioProcessor restored;
    restored.setStateInformation (state.getData(), static_cast<int> (state.getSize()));
    require (std::abs (restored.parameters.getRawParameterValue ("room_size")->load() - expected) < 0.001f,
             "space state should restore parameter values");
}
}

int main()
{
    juce::ScopedJuceInitialiser_GUI juceInitialiser;
    testReverbProducesWetSignal();
    testStateRoundTrip();
    std::cout << "All Buzzy Space tests passed.\n";
    return 0;
}
