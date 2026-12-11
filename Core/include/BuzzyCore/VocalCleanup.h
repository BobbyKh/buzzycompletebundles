#pragma once

#include "Biquad.h"
#include <juce_core/juce_core.h>
#include <cmath>

namespace buzzy::dsp
{
class VocalCleanup final
{
public:
    void prepare (float sampleRate) noexcept
    {
        rate = sampleRate;
        detector.reset();
        envelope[0] = envelope[1] = 0.0f;
        gateEnvelope[0] = gateEnvelope[1] = 0.0f;
        detector.setHighPass (rate, 4200.0f);
    }

    void setParameters (float deEss, float gate, float reduction) noexcept
    {
        deEssAmount = juce::jlimit (0.0f, 1.0f, deEss);
        gateAmount = juce::jlimit (0.0f, 1.0f, gate);
        reductionAmount = juce::jlimit (0.0f, 1.0f, reduction);
    }

    float process (float input, int channel) noexcept
    {
        const auto sibilance = std::abs (detector.process (input, channel));
        const auto detectorCoeff = std::exp (-1.0f / (rate * (sibilance > envelope[channel] ? 0.0015f : 0.045f)));
        envelope[channel] = detectorCoeff * envelope[channel] + (1.0f - detectorCoeff) * sibilance;
        const auto deEss = 1.0f - deEssAmount * juce::jlimit (0.0f, 0.75f, envelope[channel] * 5.0f);

        const auto level = std::abs (input);
        const auto gateCoeff = std::exp (-1.0f / (rate * (level > gateEnvelope[channel] ? 0.003f : 0.12f)));
        gateEnvelope[channel] = gateCoeff * gateEnvelope[channel] + (1.0f - gateCoeff) * level;
        const auto gateThreshold = 0.006f + reductionAmount * 0.035f;
        const auto gateOpen = juce::jlimit (0.0f, 1.0f, (gateEnvelope[channel] - gateThreshold) / 0.04f);
        const auto gateGain = 1.0f - gateAmount * (1.0f - gateOpen);
        return input * deEss * gateGain;
    }

private:
    Biquad detector;
    float rate = 44100.0f;
    float deEssAmount = 0.0f, gateAmount = 0.0f, reductionAmount = 0.0f;
    float envelope[2] {}, gateEnvelope[2] {};
};
}
