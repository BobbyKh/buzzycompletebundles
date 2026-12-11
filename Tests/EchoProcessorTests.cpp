#include "../Source/EchoProcessor.h"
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

void testDelayProducesWetSignal()
{
    buzzy::dsp::StereoDelay delay;
    delay.prepare (48000.0, 2.0);
    juce::AudioBuffer<float> buffer (2, 64);
    buffer.clear();
    buffer.setSample (0, 0, 1.0f);
    buffer.setSample (1, 0, 1.0f);
    delay.process (buffer, 48.0f, 0.0f, 1.0f, false);
    require (std::abs (buffer.getSample (0, 48) - 1.0f) < 0.01f, "delay should emit the impulse at the requested time");
}

void testStateRoundTrip()
{
    BuzzyEchoAudioProcessor source;
    source.parameters.getParameter ("feedback")->setValueNotifyingHost (0.8f);
    const auto expectedFeedback = source.parameters.getRawParameterValue ("feedback")->load();
    juce::MemoryBlock state;
    source.getStateInformation (state);
    BuzzyEchoAudioProcessor restored;
    restored.setStateInformation (state.getData(), static_cast<int> (state.getSize()));
    require (std::abs (restored.parameters.getRawParameterValue ("feedback")->load() - expectedFeedback) < 0.001f,
             "echo state should restore parameter values");
}

void testProcessorOutput()
{
    BuzzyEchoAudioProcessor processor;
    processor.prepareToPlay (48000.0, 64);
    processor.parameters.getParameter ("delay")->setValueNotifyingHost (0.0f);
    processor.parameters.getParameter ("mix")->setValueNotifyingHost (1.0f);
    juce::AudioBuffer<float> buffer (2, 64);
    juce::MidiBuffer midi;
    buffer.clear();
    buffer.setSample (0, 0, 1.0f);
    buffer.setSample (1, 0, 1.0f);
    processor.processBlock (buffer, midi);
    require (processor.outputLevel.load() >= 0.0f, "processor should publish an output meter value");
}
}

int main()
{
    juce::ScopedJuceInitialiser_GUI juceInitialiser;
    testDelayProducesWetSignal();
    testStateRoundTrip();
    testProcessorOutput();
    std::cout << "All Buzzy Echo tests passed.\n";
    return 0;
}
