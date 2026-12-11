#include "PluginProcessor.h"
#include <BuzzyCore/Visualizer.h>
#include "PluginEditor.h"
#include <cmath>

namespace
{
constexpr auto gainId = "gain";
constexpr auto bypassId = "bypass";
}

BuzzyGainAudioProcessor::BuzzyGainAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BuzzyGainAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        gainId, "Gain", juce::NormalisableRange<float> (0.0f, 24.0f, 0.01f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (bypassId, "Bypass", false));
    return { params.begin(), params.end() };
}

void BuzzyGainAudioProcessor::prepareToPlay (double sampleRate, int)
{
    gain.reset (sampleRate, 0.02);
    gain.setCurrentAndTargetValue (1.0f);
    inputLevel.store (0.0f);
    outputLevel.store (0.0f);
}

void BuzzyGainAudioProcessor::releaseResources() {}

bool BuzzyGainAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& mainIn = layouts.getChannelSet (true, 0);
    const auto& mainOut = layouts.getChannelSet (false, 0);
    return (mainIn == juce::AudioChannelSet::mono() || mainIn == juce::AudioChannelSet::stereo())
        && mainIn == mainOut;
}

void BuzzyGainAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    buzzy::ui::sharedVisualizer.push (buffer);
    juce::ScopedNoDenormals noDenormals;
    const auto bypassed = parameters.getRawParameterValue (bypassId)->load() > 0.5f;
    const auto targetGain = juce::Decibels::decibelsToGain (parameters.getRawParameterValue (gainId)->load());
    gain.setTargetValue (bypassed ? 1.0f : targetGain);

    float inputPeak = 0.0f;
    float outputPeak = 0.0f;
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto sampleGain = gain.getNextValue();
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto* samples = buffer.getWritePointer (channel);
            inputPeak = juce::jmax (inputPeak, std::abs (samples[sample]));
            samples[sample] *= sampleGain;
            outputPeak = juce::jmax (outputPeak, std::abs (samples[sample]));
        }
    }
    inputLevel.store (juce::jmin (inputPeak, 1.0f), std::memory_order_relaxed);
    outputLevel.store (juce::jmin (outputPeak, 1.0f), std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BuzzyGainAudioProcessor::createEditor() { return new BuzzyGainAudioProcessorEditor (*this); }

void BuzzyGainAudioProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, destination);
}

void BuzzyGainAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BuzzyGainAudioProcessor(); }
