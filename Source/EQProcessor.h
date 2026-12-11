#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <BuzzyCore/Biquad.h>
#include <atomic>

class BuzzyEQAudioProcessor final : public juce::AudioProcessor
{
public:
    BuzzyEQAudioProcessor(); ~BuzzyEQAudioProcessor() override = default;
    void prepareToPlay (double, int) override; void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Buzzy EQ"; }
    bool acceptsMidi() const override { return false; } bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; } double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; } int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {} const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override; void setStateInformation (const void*, int) override;
    juce::AudioProcessorValueTreeState parameters; std::atomic<float> inputLevel { 0 }, outputLevel { 0 };
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
private:
    buzzy::dsp::Biquad low, lowMid, mid, highMid, high; float sampleRate = 44100.0f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyEQAudioProcessor)
};
