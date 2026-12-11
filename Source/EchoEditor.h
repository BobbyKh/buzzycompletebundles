#pragma once

#include "EchoProcessor.h"
#include <BuzzyCore/DesignSystem.h>
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/PresetMenu.h>
#include <BuzzyCore/Visualizer.h>

class BuzzyEchoAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BuzzyEchoAudioProcessorEditor (BuzzyEchoAudioProcessor&);
    ~BuzzyEchoAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    BuzzyEchoAudioProcessor& processor;
    buzzy::ui::PresetMenu presetMenu { processor.parameters, "Buzzy Echo" };
    buzzy::ui::RotaryKnob delayKnob, feedbackKnob, mixKnob;
    buzzy::ui::LevelMeter inputMeter, outputMeter;
    buzzy::ui::Visualizer visualizer;
    juce::ToggleButton pingPongButton { "PING PONG" }, syncButton { "SYNC" }, bypassButton { "BYPASS" };
    juce::Label title, subtitle, delayLabel, feedbackLabel, mixLabel, inputLabel, outputLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayAttachment, feedbackAttachment, mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> pingPongAttachment, syncAttachment, bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyEchoAudioProcessorEditor)
};
