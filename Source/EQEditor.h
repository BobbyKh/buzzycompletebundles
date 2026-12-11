#pragma once
#include "EQProcessor.h"
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/PresetMenu.h>
class BuzzyEQAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer { public: explicit BuzzyEQAudioProcessorEditor(BuzzyEQAudioProcessor&); void paint(juce::Graphics&) override; void resized() override; private: void timerCallback() override; BuzzyEQAudioProcessor& processor; buzzy::ui::PresetMenu presetMenu { processor.parameters, "Buzzy EQ" }; buzzy::ui::RotaryKnob inputGain,low,lowMid,mid,highMid,high,outputGain; buzzy::ui::LevelMeter in,out; juce::ToggleButton bypass{"BYPASS"}; juce::Label title,subtitle; juce::Rectangle<int> graphArea; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttachment,a,b,lowMidAttachment,c,highMidAttachment,outputAttachment; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> d; JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyEQAudioProcessorEditor)};
