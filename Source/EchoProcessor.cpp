#include "EchoProcessor.h"
#include <BuzzyCore/Visualizer.h>
#include "EchoEditor.h"
#include <cmath>

namespace
{
constexpr auto delayId = "delay";
constexpr auto feedbackId = "feedback";
constexpr auto mixId = "mix";
constexpr auto pingPongId = "ping_pong";
constexpr auto syncId = "sync";
constexpr auto bypassId = "bypass";
}

BuzzyEchoAudioProcessor::BuzzyEchoAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BuzzyEchoAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        delayId, "Delay", juce::NormalisableRange<float> (1.0f, 2000.0f, 0.1f, 0.35f), 375.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        feedbackId, "Feedback", juce::NormalisableRange<float> (0.0f, 0.98f, 0.001f), 0.35f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        mixId, "Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (pingPongId, "Ping Pong", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (syncId, "Tempo Sync", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (bypassId, "Bypass", false));
    return { params.begin(), params.end() };
}

void BuzzyEchoAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    delay.prepare (sampleRate, 2.0);
    delayTimeMs.reset (sampleRate, 0.02);
    feedback.reset (sampleRate, 0.02);
    mix.reset (sampleRate, 0.02);
    delayTimeMs.setCurrentAndTargetValue (375.0f);
    feedback.setCurrentAndTargetValue (0.35f);
    mix.setCurrentAndTargetValue (0.35f);
    inputLevel.store (0.0f);
    outputLevel.store (0.0f);
}

void BuzzyEchoAudioProcessor::releaseResources() {}

bool BuzzyEchoAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getChannelSet (true, 0);
    const auto& output = layouts.getChannelSet (false, 0);
    return (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo()) && input == output;
}

void BuzzyEchoAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    buzzy::ui::sharedVisualizer.push (buffer);
    juce::ScopedNoDenormals noDenormals;
    const auto* delayParameter = parameters.getRawParameterValue (delayId);
    const auto* feedbackParameter = parameters.getRawParameterValue (feedbackId);
    const auto* mixParameter = parameters.getRawParameterValue (mixId);
    const auto bypassed = parameters.getRawParameterValue (bypassId)->load() > 0.5f;
    auto targetDelayMs = delayParameter->load();
    if (parameters.getRawParameterValue (syncId)->load() > 0.5f)
        if (auto* playHead = getPlayHead())
            if (auto position = playHead->getPosition())
                if (auto bpm = position->getBpm())
                    targetDelayMs = juce::jlimit (1.0, 2000.0, 60000.0 / *bpm);

    delayTimeMs.setTargetValue (static_cast<float> (targetDelayMs));
    feedback.setTargetValue (feedbackParameter->load());
    mix.setTargetValue (bypassed ? 0.0f : mixParameter->load());
    delayTimeMs.skip (buffer.getNumSamples());
    feedback.skip (buffer.getNumSamples());
    mix.skip (buffer.getNumSamples());

    float inputPeak = 0.0f;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        inputPeak = juce::jmax (inputPeak, buffer.getMagnitude (channel, 0, buffer.getNumSamples()));

    // The engine processes one block with the current smoothed settings. The short
    // smoothing window prevents clicks without allocating or touching the UI thread.
    delay.process (buffer,
                   delayTimeMs.getCurrentValue() * static_cast<float> (currentSampleRate / 1000.0),
                   feedback.getCurrentValue(),
                   mix.getCurrentValue(),
                   parameters.getRawParameterValue (pingPongId)->load() > 0.5f);

    float outputPeak = 0.0f;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        outputPeak = juce::jmax (outputPeak, buffer.getMagnitude (channel, 0, buffer.getNumSamples()));
    inputLevel.store (juce::jmin (inputPeak, 1.0f), std::memory_order_relaxed);
    outputLevel.store (juce::jmin (outputPeak, 1.0f), std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BuzzyEchoAudioProcessor::createEditor() { return new BuzzyEchoAudioProcessorEditor (*this); }

void BuzzyEchoAudioProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, destination);
}

void BuzzyEchoAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BuzzyEchoAudioProcessor(); }
