#pragma once

#include <juce_dsp/juce_dsp.h>
#include <vector>

namespace buzzy::dsp
{
class StereoReverb final
{
public:
    void prepare (double newSampleRate, int maximumBlockSize)
    {
        sampleRate = newSampleRate;
        blockSize = maximumBlockSize;
        preDelayBuffer[0].assign (static_cast<size_t> (sampleRate * 0.2) + static_cast<size_t> (blockSize) + 2u, 0.0f);
        preDelayBuffer[1].assign (preDelayBuffer[0].size(), 0.0f);
        wetBuffer.setSize (2, blockSize, false, true, true);
        juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (maximumBlockSize), 2 };
        reverb.prepare (spec);
        reset();
    }

    void reset() noexcept
    {
        std::fill (preDelayBuffer[0].begin(), preDelayBuffer[0].end(), 0.0f);
        std::fill (preDelayBuffer[1].begin(), preDelayBuffer[1].end(), 0.0f);
        writePosition = 0;
        reverb.reset();
    }

    void process (juce::AudioBuffer<float>& buffer,
                  float preDelaySamples,
                  float roomSize,
                  float damping,
                  float width,
                  float mix) noexcept
    {
        if (preDelayBuffer[0].empty() || buffer.getNumSamples() > blockSize || buffer.getNumChannels() == 0)
            return;

        const auto length = static_cast<int> (preDelayBuffer[0].size());
        const auto delay = juce::jlimit (0, length - 2, static_cast<int> (preDelaySamples));
        const auto wetAmount = juce::jlimit (0.0f, 1.0f, mix);
        const auto dryAmount = 1.0f - wetAmount;
        const auto room = juce::jlimit (0.0f, 1.0f, roomSize);
        const auto damp = juce::jlimit (0.0f, 1.0f, damping);
        const auto stereoWidth = juce::jlimit (0.0f, 1.0f, width);

        auto* wetLeft = wetBuffer.getWritePointer (0);
        auto* wetRight = wetBuffer.getWritePointer (1);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            const auto inputLeft = buffer.getSample (0, sample);
            const auto inputRight = buffer.getNumChannels() > 1 ? buffer.getSample (1, sample) : inputLeft;
            preDelayBuffer[0][static_cast<size_t> (writePosition)] = inputLeft;
            preDelayBuffer[1][static_cast<size_t> (writePosition)] = inputRight;
            auto readPosition = writePosition - delay;
            if (readPosition < 0)
                readPosition += length;
            wetLeft[sample] = preDelayBuffer[0][static_cast<size_t> (readPosition)];
            wetRight[sample] = preDelayBuffer[1][static_cast<size_t> (readPosition)];
            writePosition = (writePosition + 1) % length;
        }

        juce::dsp::Reverb::Parameters parameters;
        parameters.roomSize = room;
        parameters.damping = damp;
        parameters.wetLevel = 1.0f;
        parameters.dryLevel = 0.0f;
        parameters.width = stereoWidth;
        parameters.freezeMode = 0.0f;
        reverb.setParameters (parameters);
        juce::dsp::AudioBlock<float> wetBlock (wetBuffer);
        wetBlock = wetBlock.getSubBlock (0, static_cast<size_t> (buffer.getNumSamples()));
        juce::dsp::ProcessContextReplacing<float> context (wetBlock);
        reverb.process (context);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            const auto inputLeft = buffer.getSample (0, sample);
            const auto inputRight = buffer.getNumChannels() > 1 ? buffer.getSample (1, sample) : inputLeft;
            buffer.setSample (0, sample, inputLeft * dryAmount + wetLeft[sample] * wetAmount);
            if (buffer.getNumChannels() > 1)
                buffer.setSample (1, sample, inputRight * dryAmount + wetRight[sample] * wetAmount);
        }
    }

private:
    double sampleRate = 44100.0;
    int blockSize = 0;
    int writePosition = 0;
    std::vector<float> preDelayBuffer[2];
    juce::AudioBuffer<float> wetBuffer;
    juce::dsp::Reverb reverb;
};
}
