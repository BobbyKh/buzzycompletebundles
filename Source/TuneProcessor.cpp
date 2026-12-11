#include "TuneProcessor.h"
#include "TuneEditor.h"
#include <BuzzyCore/Visualizer.h>
#include <cmath>
#include <vector>

namespace
{
constexpr auto amountId = "correction_amount";
constexpr auto referenceId = "reference_hz";
constexpr auto keyId = "key";
constexpr auto scaleId = "scale";
constexpr auto speedId = "retune_speed";
constexpr auto humanizeId = "humanize";
constexpr auto shiftId = "pitch_shift";
constexpr auto stretchId = "time_stretch";
constexpr auto formantId = "formant_preserve";
constexpr auto harmonyId = "harmony";
constexpr auto harmonyIntervalId = "harmony_interval";
constexpr auto bypassId = "bypass";
}

BuzzyTuneAudioProcessor::BuzzyTuneAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                       .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BuzzyTuneAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterFloat>(amountId, "Correction Amount", juce::NormalisableRange<float>(0.0f, 1.0f, .001f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(referenceId, "Reference", juce::NormalisableRange<float>(400.0f, 480.0f, .1f), 440.0f));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(keyId, "Key", juce::StringArray { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(scaleId, "Scale", juce::StringArray { "Chromatic", "Major", "Minor" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(speedId, "Retune Speed", juce::NormalisableRange<float>(0.0f, 1.0f, .001f), .5f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(humanizeId, "Humanize", juce::NormalisableRange<float>(0.0f, 1.0f, .001f), .15f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(shiftId, "Pitch Shift", juce::NormalisableRange<float>(-24.0f, 24.0f, .01f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(stretchId, "Time Stretch", juce::NormalisableRange<float>(.75f, 1.5f, .001f), 1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(formantId, "Formant Preserve", juce::NormalisableRange<float>(0.0f, 1.0f, .001f), 1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>(harmonyId, "Harmony", juce::NormalisableRange<float>(0.0f, 1.0f, .001f), 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterChoice>(harmonyIntervalId, "Harmony Interval", juce::StringArray { "Third", "Fourth", "Fifth", "Octave" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterBool>(bypassId, "Bypass", false));
    return { p.begin(), p.end() };
}

void BuzzyTuneAudioProcessor::prepareToPlay(double rate, int blockSize)
{
    sampleRate = static_cast<float>(juce::jlimit(8000.0, 192000.0, rate));
    maxBlockSize = juce::jmax(1, blockSize);
    const auto bufferCapacity = static_cast<size_t>(maxBlockSize * 2);
    inputBuffers.assign(2, std::vector<float>(bufferCapacity, 0.0f));
    outputBuffers.assign(2, std::vector<float>(static_cast<size_t>(maxBlockSize), 0.0f));
    harmonyBuffers.assign(2, std::vector<float>(static_cast<size_t>(maxBlockSize), 0.0f));
    inputFifo.assign(2, std::vector<float>(bufferCapacity, 0.0f));
    fifoSamples = 0;
    stretcher.presetDefault(2, sampleRate, true);
    stretcher.reset();
    harmonyStretcher.presetDefault(2, sampleRate, true);
    harmonyStretcher.reset();
    setLatencySamples (processingLatencySamples());
    history.fill(0.0f);
    historyWrite = analysisCounter = 0;
    smoothedSemitones = 0.0f;
    detectedFrequencyHz.store (0.0f, std::memory_order_relaxed);
    detectedNoteValue.store (0.0f, std::memory_order_relaxed);
    detectedCentsValue.store (0.0f, std::memory_order_relaxed);
    detectionConfidenceValue.store (0.0f, std::memory_order_relaxed);
    targetNoteValue.store (0.0f, std::memory_order_relaxed);
    inputLevelValue.store (0.0f, std::memory_order_relaxed);
    outputLevelValue.store (0.0f, std::memory_order_relaxed);
}

bool BuzzyTuneAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const
{
    const auto& input = l.getChannelSet(true, 0);
    return (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo())
        && input == l.getChannelSet(false, 0);
}

float BuzzyTuneAudioProcessor::detectPitch(float& confidence) noexcept
{
    confidence = 0.0f;
    float rms = 0.0f;
    for (int i = 0; i < analysisSize; ++i)
    {
        const auto x = history[(historyWrite - 1 - i + historySize * 2) % historySize];
        rms += x * x;
    }
    if (rms < 0.0001f)
        return 0.0f;

    const int minLag = juce::jmax(16, static_cast<int>(sampleRate / 1000.0f));
    const int maxLag = juce::jmin(analysisSize / 2 - 1, static_cast<int>(sampleRate / 70.0f));
    float cumulative = 0.0f;
    int bestLag = 0;
    for (int lag = 2; lag <= maxLag; ++lag)
    {
        float difference = 0.0f;
        for (int i = 0; i < analysisSize - maxLag; ++i)
        {
            const auto a = history[(historyWrite - 1 - i + historySize * 2) % historySize];
            const auto b = history[(historyWrite - 1 - i - lag + historySize * 2) % historySize];
            const auto delta = a - b;
            difference += delta * delta;
        }
        yinDifference[static_cast<size_t>(lag)] = difference;
        cumulative += difference;
        const auto normalized = difference * lag / (cumulative + 1.0e-12f);
        if (lag >= minLag && normalized < 0.15f)
        {
            bestLag = lag;
            break;
        }
        if (lag >= minLag && (bestLag == 0 || normalized < yinDifference[static_cast<size_t>(bestLag)] * bestLag / (1.0e-12f + cumulative)))
            bestLag = lag;
    }
    if (bestLag <= 0)
        return 0.0f;
    auto refinedLag = static_cast<float> (bestLag);
    if (bestLag > 2 && bestLag + 1 < maxLag)
    {
        const auto left = yinDifference[static_cast<size_t> (bestLag - 1)];
        const auto centre = yinDifference[static_cast<size_t> (bestLag)];
        const auto right = yinDifference[static_cast<size_t> (bestLag + 1)];
        const auto denominator = left - 2.0f * centre + right;
        if (std::abs (denominator) > 1.0e-9f)
            refinedLag += 0.5f * (left - right) / denominator;
    }
    const auto normalized = yinDifference[static_cast<size_t>(bestLag)] * bestLag / (cumulative + 1.0e-12f);
    confidence = juce::jlimit(0.0f, 1.0f, 1.0f - normalized);
    return confidence > .65f ? sampleRate / juce::jlimit (1.0f, static_cast<float> (maxLag), refinedLag) : 0.0f;
}

float BuzzyTuneAudioProcessor::nearestScaleNote(float note, int key, int scale) noexcept
{
    if (scale == 0)
        return std::round(note);
    constexpr int major[] { 0, 2, 4, 5, 7, 9, 11 };
    constexpr int minor[] { 0, 2, 3, 5, 7, 8, 10 };
    const auto* degrees = scale == 1 ? major : minor;
    float best = note;
    float distance = 100.0f;
    for (int degree = 0; degree < 7; ++degree)
    {
        const auto scaleNote = static_cast<float>(key + degrees[degree]);
        const auto octave = static_cast<int>(std::round((note - scaleNote) / 12.0f));
        for (int offset = -1; offset <= 1; ++offset)
        {
            const auto candidate = scaleNote + 12.0f * static_cast<float>(octave + offset);
            const auto d = std::abs(candidate - note);
            if (d < distance) { distance = d; best = candidate; }
        }
    }
    return best;
}

void BuzzyTuneAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    buzzy::ui::sharedVisualizer.push (buffer);
    const auto channels = juce::jmin(2, buffer.getNumChannels());
    if (buffer.getNumSamples() > maxBlockSize || channels == 0)
        return;
    float inputPeak = 0.0f;
    for (int c = 0; c < channels; ++c)
        inputPeak = juce::jmax (inputPeak, buffer.getMagnitude (c, 0, buffer.getNumSamples()));
    inputLevelValue.store (inputPeak, std::memory_order_relaxed);
    const bool bypassed = parameters.getRawParameterValue(bypassId)->load() > .5f;
    const auto amount = parameters.getRawParameterValue(amountId)->load();
    const auto harmony = parameters.getRawParameterValue(harmonyId)->load();
    const auto stretch = parameters.getRawParameterValue(stretchId)->load();
    if (bypassed || (amount <= 0.0f && std::abs(parameters.getRawParameterValue(shiftId)->load()) < .001f && harmony <= 0.0f && std::abs(stretch - 1.0f) < .001f))
    {
        outputLevelValue.store (inputPeak, std::memory_order_relaxed);
        return;
    }

    const auto fifoCapacity = static_cast<int>(inputFifo[0].size());
    if (fifoSamples + buffer.getNumSamples() > fifoCapacity)
    {
        const auto discard = fifoSamples + buffer.getNumSamples() - fifoCapacity;
        for (int c = 0; c < 2; ++c)
            std::move(inputFifo[static_cast<size_t>(c)].begin() + discard,
                      inputFifo[static_cast<size_t>(c)].begin() + fifoSamples,
                      inputFifo[static_cast<size_t>(c)].begin());
        fifoSamples -= discard;
    }
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            inputFifo[static_cast<size_t>(c)][static_cast<size_t>(fifoSamples + i)] = c < channels ? buffer.getSample(c, i) : 0.0f;
    fifoSamples += buffer.getNumSamples();
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        float sample = buffer.getSample (0, i);
        if (channels > 1)
            sample = 0.5f * (sample + buffer.getSample (1, i));
        history[static_cast<size_t>(historyWrite)] = sample;
        historyWrite = (historyWrite + 1) % historySize;
        if (++analysisCounter >= 256)
        {
            analysisCounter = 0;
            float confidence = 0.0f;
            const auto detected = detectPitch(confidence);
            if (detected > 0.0f)
            {
                const auto reference = parameters.getRawParameterValue(referenceId)->load();
                const auto note = 12.0f * std::log2(detected / reference);
                // The note value is relative to the reference pitch (A), while
                // the UI key is expressed as a C-based chromatic pitch class.
                const auto target = nearestScaleNote(note, static_cast<int>(parameters.getRawParameterValue(keyId)->load()) - 9, static_cast<int>(parameters.getRawParameterValue(scaleId)->load()));
                detectedFrequencyHz.store (detected, std::memory_order_relaxed);
                detectedNoteValue.store (note, std::memory_order_relaxed);
                detectedCentsValue.store ((note - target) * 100.0f, std::memory_order_relaxed);
                detectionConfidenceValue.store (confidence, std::memory_order_relaxed);
                targetNoteValue.store (target, std::memory_order_relaxed);
                const auto correction = (target - note) * amount + parameters.getRawParameterValue(shiftId)->load();
                const auto human = parameters.getRawParameterValue(humanizeId)->load();
                const auto desired = correction * (1.0f - human * .35f);
                const auto response = .01f + parameters.getRawParameterValue(speedId)->load() * .35f;
                smoothedSemitones += response * (desired - smoothedSemitones) * confidence;
            }
            else
            {
                detectionConfidenceValue.store (0.0f, std::memory_order_relaxed);
            }
        }
    }

    const auto formant = parameters.getRawParameterValue(formantId)->load();
    const auto inputSamples = juce::jlimit(1, maxBlockSize * 2 - 1, static_cast<int>(std::round(buffer.getNumSamples() / stretch)));
    if (fifoSamples < inputSamples)
    {
        for (int c = 0; c < 2; ++c)
            std::fill(inputFifo[static_cast<size_t>(c)].begin() + fifoSamples,
                      inputFifo[static_cast<size_t>(c)].begin() + inputSamples, 0.0f);
        fifoSamples = inputSamples;
    }
    for (int c = 0; c < 2; ++c)
        std::copy_n(inputFifo[static_cast<size_t>(c)].data(), inputSamples, inputBuffers[static_cast<size_t>(c)].data());
    for (int c = 0; c < 2; ++c)
        std::move(inputFifo[static_cast<size_t>(c)].begin() + inputSamples,
                  inputFifo[static_cast<size_t>(c)].begin() + fifoSamples,
                  inputFifo[static_cast<size_t>(c)].begin());
    fifoSamples -= inputSamples;
    stretcher.setTransposeSemitones(smoothedSemitones);
    stretcher.setFormantSemitones(-smoothedSemitones * formant, false);
    const int harmonySteps[] { 3, 5, 7, 12 };
    const auto harmonyInterval = harmonySteps[juce::jlimit(0, 3, static_cast<int>(parameters.getRawParameterValue(harmonyIntervalId)->load()))];
    harmonyStretcher.setTransposeSemitones(smoothedSemitones + static_cast<float>(harmonyInterval));
    harmonyStretcher.setFormantSemitones(-(smoothedSemitones + static_cast<float>(harmonyInterval)) * formant, false);
    std::array<float*, 2> in { inputBuffers[0].data(), inputBuffers[1].data() };
    std::array<float*, 2> out { outputBuffers[0].data(), outputBuffers[1].data() };
    std::array<float*, 2> harmonyOut { harmonyBuffers[0].data(), harmonyBuffers[1].data() };
    stretcher.process(in, inputSamples, out, buffer.getNumSamples());
    if (harmony > 0.0f)
        harmonyStretcher.process(in, inputSamples, harmonyOut, buffer.getNumSamples());
    const auto mix = juce::jlimit(0.0f, 1.0f, harmony);
    for (int c = 0; c < channels; ++c)
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const auto main = outputBuffers[static_cast<size_t>(c)][static_cast<size_t>(i)];
            const auto harmonySample = harmony > 0.0f ? harmonyBuffers[static_cast<size_t>(c)][static_cast<size_t>(i)] : 0.0f;
            buffer.setSample(c, i, main * (1.0f - mix * .5f) + harmonySample * (mix * .5f));
        }
    float outputPeak = 0.0f;
    for (int c = 0; c < channels; ++c)
        outputPeak = juce::jmax (outputPeak, buffer.getMagnitude (c, 0, buffer.getNumSamples()));
    outputLevelValue.store (outputPeak, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BuzzyTuneAudioProcessor::createEditor() { return new BuzzyTuneAudioProcessorEditor(*this); }
void BuzzyTuneAudioProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = parameters.copyState().createXml()) copyXmlToBinary(*x, d); }
void BuzzyTuneAudioProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BuzzyTuneAudioProcessor(); }
