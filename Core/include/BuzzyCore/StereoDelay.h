#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>

namespace buzzy::dsp
{
class StereoDelay final
{
public:
    void prepare (double newSampleRate, double maximumDelaySeconds)
    {
        sampleRate = newSampleRate;
        const auto length = static_cast<size_t> (std::ceil (sampleRate * maximumDelaySeconds)) + 2u;
        delayBuffer[0].assign (length, 0.0f);
        delayBuffer[1].assign (length, 0.0f);
        writePosition = 0;
        filteredFeedback[0] = filteredFeedback[1] = 0.0f;
    }

    void reset() noexcept
    {
        std::fill (delayBuffer[0].begin(), delayBuffer[0].end(), 0.0f);
        std::fill (delayBuffer[1].begin(), delayBuffer[1].end(), 0.0f);
        writePosition = 0;
        filteredFeedback[0] = filteredFeedback[1] = 0.0f;
    }

    void process (juce::AudioBuffer<float>& buffer,
                  float delaySamples,
                  float feedback,
                  float mix,
                  bool pingPong) noexcept
    {
        if (delayBuffer[0].empty() || buffer.getNumChannels() == 0)
            return;

        const auto delay = juce::jlimit (1.0f, static_cast<float> (delayBuffer[0].size() - 2u), delaySamples);
        const auto feedbackAmount = juce::jlimit (0.0f, 0.98f, feedback);
        const auto wetAmount = juce::jlimit (0.0f, 1.0f, mix);
        const auto dryAmount = 1.0f - wetAmount;
        const auto bufferLength = static_cast<int> (delayBuffer[0].size());

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            const auto readPosition = static_cast<float> (writePosition) - delay;
            auto readFloor = static_cast<int> (std::floor (readPosition));
            auto fraction = readPosition - static_cast<float> (readFloor);
            while (readFloor < 0)
                readFloor += bufferLength;
            const auto readNext = (readFloor + 1) % bufferLength;
            const auto delayedLeft = delayBuffer[0][static_cast<size_t> (readFloor)] * (1.0f - fraction)
                                   + delayBuffer[0][static_cast<size_t> (readNext)] * fraction;
            const auto delayedRight = delayBuffer[1][static_cast<size_t> (readFloor)] * (1.0f - fraction)
                                    + delayBuffer[1][static_cast<size_t> (readNext)] * fraction;

            const auto inputLeft = buffer.getSample (0, sample);
            const auto inputRight = buffer.getNumChannels() > 1 ? buffer.getSample (1, sample) : inputLeft;
            filteredFeedback[0] += 0.2f * (delayedLeft - filteredFeedback[0]);
            filteredFeedback[1] += 0.2f * (delayedRight - filteredFeedback[1]);

            const auto feedbackLeft = pingPong ? filteredFeedback[1] : filteredFeedback[0];
            const auto feedbackRight = pingPong ? filteredFeedback[0] : filteredFeedback[1];
            delayBuffer[0][static_cast<size_t> (writePosition)] = inputLeft + feedbackLeft * feedbackAmount;
            delayBuffer[1][static_cast<size_t> (writePosition)] = inputRight + feedbackRight * feedbackAmount;
            buffer.setSample (0, sample, inputLeft * dryAmount + delayedLeft * wetAmount);
            if (buffer.getNumChannels() > 1)
                buffer.setSample (1, sample, inputRight * dryAmount + delayedRight * wetAmount);
            writePosition = (writePosition + 1) % bufferLength;
        }
    }

private:
    double sampleRate = 44100.0;
    std::vector<float> delayBuffer[2];
    float filteredFeedback[2] { 0.0f, 0.0f };
    int writePosition = 0;
};
}
