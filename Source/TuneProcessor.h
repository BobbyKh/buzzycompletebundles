#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <signalsmith-stretch/signalsmith-stretch.h>
#include <array>
#include <atomic>
#include <vector>

// Buzzy Tune is a monophonic correction processor. YIN supplies the voiced
// fundamental estimate and Signalsmith supplies the real-time pitch/formant
// preserving spectral transformation.
class BuzzyTuneAudioProcessor final : public juce::AudioProcessor
{
public:
    BuzzyTuneAudioProcessor();
    ~BuzzyTuneAudioProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Buzzy Tune"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    int processingLatencySamples() const noexcept { return stretcher.inputLatency() + stretcher.outputLatency(); }
    float detectedFrequency() const noexcept { return detectedFrequencyHz.load (std::memory_order_relaxed); }
    float detectedNote() const noexcept { return detectedNoteValue.load (std::memory_order_relaxed); }
    float detectedCents() const noexcept { return detectedCentsValue.load (std::memory_order_relaxed); }
    float detectionConfidence() const noexcept { return detectionConfidenceValue.load (std::memory_order_relaxed); }
    float targetNote() const noexcept { return targetNoteValue.load (std::memory_order_relaxed); }
    float inputLevel() const noexcept { return inputLevelValue.load (std::memory_order_relaxed); }
    float outputLevel() const noexcept { return outputLevelValue.load (std::memory_order_relaxed); }
    float latencyMilliseconds() const noexcept { return 1000.0f * static_cast<float> (processingLatencySamples()) / sampleRate; }

private:
    static constexpr int analysisSize = 1024;
    static constexpr int historySize = 4096;
    float sampleRate = 44100.0f;
    int maxBlockSize = 0;
    int historyWrite = 0;
    int analysisCounter = 0;
    float smoothedSemitones = 0.0f;
    std::array<float, historySize> history{};
    std::array<float, analysisSize / 2> yinDifference{};
    std::vector<std::vector<float>> inputBuffers;
    std::vector<std::vector<float>> outputBuffers;
    std::vector<std::vector<float>> harmonyBuffers;
    std::vector<std::vector<float>> inputFifo;
    int fifoSamples = 0;
    signalsmith::stretch::SignalsmithStretch<float> stretcher { 0x42555a59 };
    signalsmith::stretch::SignalsmithStretch<float> harmonyStretcher { 0x42555a5a };
    std::atomic<float> detectedFrequencyHz { 0.0f };
    std::atomic<float> detectedNoteValue { 0.0f };
    std::atomic<float> detectedCentsValue { 0.0f };
    std::atomic<float> detectionConfidenceValue { 0.0f };
    std::atomic<float> targetNoteValue { 0.0f };
    std::atomic<float> inputLevelValue { 0.0f };
    std::atomic<float> outputLevelValue { 0.0f };

    float detectPitch(float& confidence) noexcept;
    static float nearestScaleNote(float note, int key, int scale) noexcept;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyTuneAudioProcessor)
};
