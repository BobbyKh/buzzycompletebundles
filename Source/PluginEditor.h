#pragma once

#include "PluginProcessor.h"
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/RotaryKnob.h>

class BuzzyGainAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BuzzyGainAudioProcessorEditor (BuzzyGainAudioProcessor&);
    ~BuzzyGainAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    BuzzyGainAudioProcessor& processor;
    buzzy::ui::RotaryKnob gainKnob;
    buzzy::ui::LevelMeter inputMeter, outputMeter;
    juce::ToggleButton bypassButton { "BYPASS" };
    juce::Label title, subtitle, gainLabel, inputLabel, outputLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyGainAudioProcessorEditor)
};
