#include "UtilityProcessor.h"
#include "UtilityEditor.h"
#include <BuzzyCore/Visualizer.h>
#include <cmath>
#include <vector>

#ifndef BUZZY_UTILITY_MODE
#define BUZZY_UTILITY_MODE 1
#endif

namespace
{
constexpr auto amountId = "amount";
constexpr auto frequencyId = "frequency";
constexpr auto thresholdId = "threshold";
constexpr auto mixId = "mix";
constexpr auto outputId = "output";
constexpr auto bypassId = "bypass";
}

BuzzyUtilityAudioProcessor::BuzzyUtilityAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BuzzyUtilityAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
#if BUZZY_UTILITY_MODE == 1
    p.push_back (std::make_unique<juce::AudioParameterFloat> (amountId, "Reduction", juce::NormalisableRange<float> (0.0f, 1.0f), 0.45f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (frequencyId, "Sibilance", juce::NormalisableRange<float> (3500.0f, 10000.0f), 6000.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (thresholdId, "Threshold", juce::NormalisableRange<float> (0.0f, 1.0f), 0.15f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f));
#elif BUZZY_UTILITY_MODE == 2
    p.push_back (std::make_unique<juce::AudioParameterFloat> (amountId, "Reduction", juce::NormalisableRange<float> (0.0f, 1.0f), 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (thresholdId, "Threshold", juce::NormalisableRange<float> (0.0f, 1.0f), 0.08f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (frequencyId, "Focus", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f));
#elif BUZZY_UTILITY_MODE == 3
    p.push_back (std::make_unique<juce::AudioParameterFloat> (amountId, "Ceiling", juce::NormalisableRange<float> (-12.0f, 0.0f), -1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (frequencyId, "Release", juce::NormalisableRange<float> (10.0f, 1000.0f), 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Lookahead", juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (outputId, "Output", juce::NormalisableRange<float> (-12.0f, 12.0f), 0.0f));
#elif BUZZY_UTILITY_MODE == 4
    p.push_back (std::make_unique<juce::AudioParameterFloat> (amountId, "Drive", juce::NormalisableRange<float> (0.0f, 1.0f), 0.25f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (frequencyId, "Tone", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (thresholdId, "Character", juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Mix", juce::NormalisableRange<float> (0.0f, 1.0f), 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (outputId, "Output", juce::NormalisableRange<float> (-12.0f, 12.0f), 0.0f));
#else
    p.push_back (std::make_unique<juce::AudioParameterFloat> (amountId, "Width", juce::NormalisableRange<float> (0.0f, 2.0f), 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (frequencyId, "Mid", juce::NormalisableRange<float> (0.0f, 2.0f), 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (thresholdId, "Side", juce::NormalisableRange<float> (0.0f, 2.0f), 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Balance", juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f));
#endif
    p.push_back (std::make_unique<juce::AudioParameterBool> (bypassId, "Bypass", false));
    return { p.begin(), p.end() };
}

const juce::String BuzzyUtilityAudioProcessor::getName() const
{
#if BUZZY_UTILITY_MODE == 1
    return "Buzzy De-Esser";
#elif BUZZY_UTILITY_MODE == 2
    return "Buzzy Noise Reduction";
#elif BUZZY_UTILITY_MODE == 3
    return "Buzzy Limiter";
#elif BUZZY_UTILITY_MODE == 4
    return "Buzzy Saturator";
#else
    return "Buzzy Stereo Shaper";
#endif
}

void BuzzyUtilityAudioProcessor::prepareToPlay (double rate, int)
{
    sampleRate = static_cast<float> (rate);
    envelope[0] = envelope[1] = 0.0f;
    detector.reset();
    detector.setHighPass (sampleRate, 4500.0f);
    inputLevel = outputLevel = 0.0f;
}

bool BuzzyUtilityAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getChannelSet (true, 0);
    return (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo()) && input == layouts.getChannelSet (false, 0);
}

void BuzzyUtilityAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    buzzy::ui::sharedVisualizer.push (buffer);
    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto bypassed = parameters.getRawParameterValue (bypassId)->load() > 0.5f;
    const auto in = channels > 0 ? buffer.getMagnitude (0, 0, buffer.getNumSamples()) : 0.0f;
    inputLevel.store (juce::jmin (in, 1.0f));
    if (bypassed) { outputLevel.store (juce::jmin (in, 1.0f)); return; }
    const auto amount = parameters.getRawParameterValue (amountId)->load();
    const auto second = parameters.getRawParameterValue (frequencyId)->load();
    const auto* thirdParameter = parameters.getRawParameterValue (thresholdId);
    const auto third = thirdParameter != nullptr ? thirdParameter->load() : 0.0f;
    const auto mix = parameters.getRawParameterValue (mixId)->load();
    const auto* outputParameter = parameters.getRawParameterValue (outputId);
#if BUZZY_UTILITY_MODE == 1
    detector.setHighPass (sampleRate, second);
#endif
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
#if BUZZY_UTILITY_MODE == 5
        const auto left = buffer.getSample (0, i);
        const auto right = channels > 1 ? buffer.getSample (1, i) : left;
        const auto mid = 0.5f * (left + right) * second;
        const auto side = 0.5f * (left - right) * amount;
        const auto balancedMid = mid * (mix < 0.0f ? 1.0f + mix : 1.0f - mix);
        const auto balancedSide = side * (mix < 0.0f ? 1.0f - mix : 1.0f + mix);
        buffer.setSample (0, i, balancedMid + balancedSide);
        if (channels > 1) buffer.setSample (1, i, balancedMid - balancedSide);
#elif BUZZY_UTILITY_MODE == 4
        for (int c = 0; c < channels; ++c) { const auto dry = buffer.getSample (c, i); const auto wet = std::tanh (dry * (1.0f + amount * (8.0f + second * 8.0f + third * 8.0f))); buffer.setSample (c, i, dry + (wet - dry) * mix); }
#elif BUZZY_UTILITY_MODE == 3
        const auto ceiling = juce::Decibels::decibelsToGain (amount);
        for (int c = 0; c < channels; ++c)
        {
            const auto x = buffer.getSample (c, i);
            const auto magnitude = std::abs (x);
            const auto release = std::exp (-1.0f / (sampleRate * juce::jmax (10.0f, second) * 0.001f));
            envelope[c] = magnitude > envelope[c] ? magnitude : envelope[c] * release;
            const auto gain = envelope[c] > ceiling ? ceiling / (envelope[c] + 1.0e-9f) : 1.0f;
            buffer.setSample (c, i, x * (1.0f - mix * 0.25f * (1.0f - gain)) * gain);
        }
#elif BUZZY_UTILITY_MODE == 1
        for (int c = 0; c < channels; ++c)
        {
            const auto dry = buffer.getSample (c, i);
            const auto sibilance = std::abs (detector.process (dry, c));
            const auto over = juce::jlimit (0.0f, 1.0f, (sibilance - third) * 8.0f);
            const auto gain = 1.0f - amount * over;
            buffer.setSample (c, i, dry * (1.0f - mix) + dry * gain * mix);
        }
#else
        for (int c = 0; c < channels; ++c) { const auto dry = buffer.getSample (c, i); const auto level = std::abs (dry); const auto gateThreshold = third * (0.5f + 0.5f * second); const auto gain = level < gateThreshold * 0.25f ? 1.0f - amount * (1.0f - level / (gateThreshold * 0.25f + 1.0e-6f)) : 1.0f; buffer.setSample (c, i, dry * (1.0f - mix) + dry * gain * mix); }
#endif
        if (outputParameter != nullptr)
        {
            const auto outputGain = juce::Decibels::decibelsToGain (outputParameter->load());
            for (int c = 0; c < channels; ++c)
                buffer.getWritePointer (c)[i] *= outputGain;
        }
    }
    outputLevel.store (juce::jmin (buffer.getMagnitude (0, 0, buffer.getNumSamples()), 1.0f));
}

void BuzzyUtilityAudioProcessor::getStateInformation (juce::MemoryBlock& data) { if (auto xml = parameters.copyState().createXml()) copyXmlToBinary (*xml, data); }
void BuzzyUtilityAudioProcessor::setStateInformation (const void* data, int size) { if (auto xml = getXmlFromBinary (data, size)) if (xml->hasTagName (parameters.state.getType())) parameters.replaceState (juce::ValueTree::fromXml (*xml)); }
juce::AudioProcessorEditor* BuzzyUtilityAudioProcessor::createEditor() { return new BuzzyUtilityAudioProcessorEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BuzzyUtilityAudioProcessor(); }
