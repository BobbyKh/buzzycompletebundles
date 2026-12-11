#include "SpaceProcessor.h"
#include <BuzzyCore/Visualizer.h>
#include "SpaceEditor.h"

namespace
{
constexpr auto preDelayId = "pre_delay";
constexpr auto roomSizeId = "room_size";
constexpr auto dampingId = "damping";
constexpr auto widthId = "width";
constexpr auto mixId = "mix";
constexpr auto bypassId = "bypass";
}

BuzzySpaceAudioProcessor::BuzzySpaceAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BuzzySpaceAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back (std::make_unique<juce::AudioParameterFloat> (preDelayId, "Pre Delay", juce::NormalisableRange<float> (0.0f, 200.0f, 0.1f), 20.0f, juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (roomSizeId, "Room Size", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.65f, juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (dampingId, "Damping", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f, juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (widthId, "Width", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 1.0f, juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (mixId, "Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.3f, juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (bypassId, "Bypass", false));
    return { params.begin(), params.end() };
}

void BuzzySpaceAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    reverb.prepare (sampleRate, samplesPerBlock);
    preDelay.reset (sampleRate, 0.02);
    roomSize.reset (sampleRate, 0.02);
    damping.reset (sampleRate, 0.02);
    width.reset (sampleRate, 0.02);
    mix.reset (sampleRate, 0.02);
    preDelay.setCurrentAndTargetValue (20.0f);
    roomSize.setCurrentAndTargetValue (0.65f);
    damping.setCurrentAndTargetValue (0.35f);
    width.setCurrentAndTargetValue (1.0f);
    mix.setCurrentAndTargetValue (0.3f);
    inputLevel.store (0.0f);
    outputLevel.store (0.0f);
}

void BuzzySpaceAudioProcessor::releaseResources() {}

bool BuzzySpaceAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getChannelSet (true, 0);
    const auto& output = layouts.getChannelSet (false, 0);
    return (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo()) && input == output;
}

void BuzzySpaceAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    buzzy::ui::sharedVisualizer.push (buffer);
    juce::ScopedNoDenormals noDenormals;
    const auto bypassed = parameters.getRawParameterValue (bypassId)->load() > 0.5f;
    preDelay.setTargetValue (parameters.getRawParameterValue (preDelayId)->load());
    roomSize.setTargetValue (parameters.getRawParameterValue (roomSizeId)->load());
    damping.setTargetValue (parameters.getRawParameterValue (dampingId)->load());
    width.setTargetValue (parameters.getRawParameterValue (widthId)->load());
    mix.setTargetValue (bypassed ? 0.0f : parameters.getRawParameterValue (mixId)->load());
    const auto samples = buffer.getNumSamples();
    preDelay.skip (samples);
    roomSize.skip (samples);
    damping.skip (samples);
    width.skip (samples);
    mix.skip (samples);

    float inputPeak = 0.0f;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        inputPeak = juce::jmax (inputPeak, buffer.getMagnitude (channel, 0, samples));
    reverb.process (buffer,
                    preDelay.getCurrentValue() * static_cast<float> (currentSampleRate / 1000.0),
                    roomSize.getCurrentValue(), damping.getCurrentValue(), width.getCurrentValue(), mix.getCurrentValue());
    float outputPeak = 0.0f;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        outputPeak = juce::jmax (outputPeak, buffer.getMagnitude (channel, 0, samples));
    inputLevel.store (juce::jmin (inputPeak, 1.0f), std::memory_order_relaxed);
    outputLevel.store (juce::jmin (outputPeak, 1.0f), std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BuzzySpaceAudioProcessor::createEditor() { return new BuzzySpaceAudioProcessorEditor (*this); }

void BuzzySpaceAudioProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, destination);
}

void BuzzySpaceAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BuzzySpaceAudioProcessor(); }
