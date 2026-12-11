#pragma once

#include "SpaceProcessor.h"
#include <BuzzyCore/DesignSystem.h>
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/PresetMenu.h>
#include <BuzzyCore/Visualizer.h>

class BuzzySpaceAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BuzzySpaceAudioProcessorEditor (BuzzySpaceAudioProcessor&);
    ~BuzzySpaceAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    BuzzySpaceAudioProcessor& processor;
    buzzy::ui::PresetMenu presetMenu { processor.parameters, "Buzzy Space" };
    buzzy::ui::RotaryKnob preDelayKnob, roomSizeKnob, dampingKnob, widthKnob, mixKnob;
    buzzy::ui::LevelMeter inputMeter, outputMeter;
    buzzy::ui::Visualizer visualizer;
    juce::ToggleButton bypassButton { "BYPASS" };
    juce::Label title, subtitle, preDelayLabel, roomSizeLabel, dampingLabel, widthLabel, mixLabel, inputLabel, outputLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> preDelayAttachment, roomSizeAttachment, dampingAttachment, widthAttachment, mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzySpaceAudioProcessorEditor)
};
