#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <BuzzyCore/StereoReverb.h>
#include <atomic>

class BuzzySpaceAudioProcessor final : public juce::AudioProcessor
{
public:
    BuzzySpaceAudioProcessor();
    ~BuzzySpaceAudioProcessor() override = default;
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Buzzy Space"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }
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
    buzzy::dsp::StereoReverb reverb;
    double currentSampleRate = 44100.0;
    juce::SmoothedValue<float> preDelay, roomSize, damping, width, mix;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzySpaceAudioProcessor)
};
