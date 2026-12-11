#pragma once
#include "EQProcessor.h"
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/LevelMeter.h>
class BuzzyEQAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer { public: explicit BuzzyEQAudioProcessorEditor(BuzzyEQAudioProcessor&); void paint(juce::Graphics&) override; void resized() override; private: void timerCallback() override; BuzzyEQAudioProcessor& processor; buzzy::ui::RotaryKnob low,mid,high; buzzy::ui::LevelMeter in,out; juce::ToggleButton bypass{"BYPASS"}; juce::Label title,subtitle; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> a,b,c; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> d; JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyEQAudioProcessorEditor)};
