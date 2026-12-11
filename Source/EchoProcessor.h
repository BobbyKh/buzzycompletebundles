#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <BuzzyCore/StereoDelay.h>
#include <atomic>

class BuzzyEchoAudioProcessor final : public juce::AudioProcessor
{
public:
    BuzzyEchoAudioProcessor();
    ~BuzzyEchoAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Buzzy Echo"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    std::atomic<float> inputLevel { 0.0f };
    std::atomic<float> outputLevel { 0.0f };
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    buzzy::dsp::StereoDelay delay;
    double currentSampleRate = 44100.0;
    juce::SmoothedValue<float> delayTimeMs;
    juce::SmoothedValue<float> feedback;
    juce::SmoothedValue<float> mix;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyEchoAudioProcessor)
};
