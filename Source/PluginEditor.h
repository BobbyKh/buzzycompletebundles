#pragma once

#include "PluginProcessor.h"
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/PresetMenu.h>
#include <BuzzyCore/Visualizer.h>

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
    buzzy::ui::PresetMenu presetMenu { processor.parameters, "Buzzy Gain" };
    buzzy::ui::RotaryKnob gainKnob;
    buzzy::ui::LevelMeter inputMeter, outputMeter;
    buzzy::ui::Visualizer visualizer;
    juce::ToggleButton bypassButton { "BYPASS" };
    juce::Label title, subtitle, gainLabel, inputLabel, outputLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyGainAudioProcessorEditor)
};
