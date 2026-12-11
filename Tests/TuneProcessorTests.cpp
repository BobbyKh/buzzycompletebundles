#include "../Source/TuneProcessor.h"
#include <cmath>
#include <iostream>
#include <vector>

namespace
{
float estimateFrequency (const std::vector<float>& samples, float sampleRate)
{
    int crossings = 0;
    for (size_t i = 1; i < samples.size(); ++i)
        if (samples[i - 1] <= 0.0f && samples[i] > 0.0f)
            ++crossings;
    return crossings * sampleRate / static_cast<float>(samples.size());
}

bool finiteAndBounded (const juce::AudioBuffer<float>& buffer)
{
    for (int c = 0; c < buffer.getNumChannels(); ++c)
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            if (!std::isfinite (buffer.getSample (c, i)) || std::abs (buffer.getSample (c, i)) > 2.0f)
                return false;
    return true;
}
}

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    BuzzyTuneAudioProcessor processor;
    constexpr float sampleRate = 48000.0f;
    constexpr int blockSize = 128;
    processor.prepareToPlay (sampleRate, blockSize);
    processor.parameters.getParameter ("correction_amount")->setValueNotifyingHost (1.0f);
    processor.parameters.getParameter ("retune_speed")->setValueNotifyingHost (1.0f);
    processor.parameters.getParameter ("bypass")->setValueNotifyingHost (0.0f);

    juce::AudioBuffer<float> buffer (2, blockSize);
    juce::MidiBuffer midi;
    std::vector<float> output;
    output.reserve (blockSize * 160);
    constexpr float inputFrequency = 240.0f;
    for (int block = 0; block < 180; ++block)
    {
        for (int i = 0; i < blockSize; ++i)
        {
            const auto sample = 0.35f * std::sin (2.0f * juce::MathConstants<float>::pi * inputFrequency * (block * blockSize + i) / sampleRate);
            buffer.setSample (0, i, sample);
            buffer.setSample (1, i, sample);
        }
        processor.processBlock (buffer, midi);
        if (!finiteAndBounded (buffer))
            return 1;
        if (block > 100)
            for (int i = 0; i < blockSize; ++i)
                output.push_back (buffer.getSample (0, i));
    }

    const auto correctedFrequency = estimateFrequency (output, sampleRate);
    if (output.empty() || std::abs (correctedFrequency - 246.9417f) > 15.0f)
        return 1;

    if (processor.processingLatencySamples() <= 0)
        return 1;

    processor.parameters.getParameter ("bypass")->setValueNotifyingHost (0.0f);
    juce::uint32 noiseState = 0x12345678;
    float inputEnergy = 0.0f;
    float outputEnergy = 0.0f;
    for (int block = 0; block < 80; ++block)
    {
        for (int i = 0; i < blockSize; ++i)
        {
            noiseState = noiseState * 1664525u + 1013904223u;
            const auto sample = (static_cast<float> (noiseState >> 8) / 16777216.0f - .5f) * .2f;
            buffer.setSample (0, i, sample);
            buffer.setSample (1, i, sample);
            inputEnergy += sample * sample;
        }
        processor.processBlock (buffer, midi);
        if (!finiteAndBounded (buffer))
            return 1;
        for (int i = 0; i < blockSize; ++i)
            outputEnergy += buffer.getSample (0, i) * buffer.getSample (0, i);
    }
    if (outputEnergy <= inputEnergy * .001f)
        return 1;

    signalsmith::stretch::SignalsmithStretch<float> offlineStretch (0x42555a5b);
    offlineStretch.presetDefault (1, sampleRate, false);
    std::vector<float> source (static_cast<size_t> (sampleRate), 0.0f);
    std::vector<float> rendered (static_cast<size_t> (sampleRate * 1.25f), 0.0f);
    for (size_t i = 0; i < source.size(); ++i)
        source[i] = .2f * std::sin (2.0f * juce::MathConstants<float>::pi * 220.0f * static_cast<float> (i) / sampleRate);
    std::array<float*, 1> sourceChannels { source.data() };
    std::array<float*, 1> renderedChannels { rendered.data() };
    if (!offlineStretch.exact (sourceChannels, static_cast<int> (source.size()), renderedChannels, static_cast<int> (rendered.size())))
        return 1;
    for (const auto sample : rendered)
        if (!std::isfinite (sample) || std::abs (sample) > 1.0f)
            return 1;

    processor.parameters.getParameter ("bypass")->setValueNotifyingHost (1.0f);
    for (int i = 0; i < blockSize; ++i)
    {
        buffer.setSample (0, i, 0.25f);
        buffer.setSample (1, i, -0.125f);
    }
    processor.processBlock (buffer, midi);
    for (int i = 0; i < blockSize; ++i)
        if (std::abs (buffer.getSample (0, i) - 0.25f) > 1.0e-6f || std::abs (buffer.getSample (1, i) + 0.125f) > 1.0e-6f)
            return 1;

    std::cout << "Buzzy Tune YIN/Signalsmith quality tests passed.\n";
    return 0;
}
