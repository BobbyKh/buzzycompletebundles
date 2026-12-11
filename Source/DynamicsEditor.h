#pragma once
#include "DynamicsProcessor.h"
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/PresetMenu.h>
class BuzzyDynamicsAudioProcessorEditor final:public juce::AudioProcessorEditor,private juce::Timer{public:explicit BuzzyDynamicsAudioProcessorEditor(BuzzyDynamicsAudioProcessor&);void paint(juce::Graphics&)override;void resized()override;private:void timerCallback()override;BuzzyDynamicsAudioProcessor&processor;buzzy::ui::PresetMenu presetMenu{processor.parameters,"Buzzy Dynamics"};buzzy::ui::RotaryKnob threshold,ratio,attack,release,makeup;buzzy::ui::LevelMeter in,out;juce::ToggleButton multiband{"3-BAND"},bypass{"BYPASS"};juce::Label title,inputLabel,outputLabel;std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>a,b,c,d,e;std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>multibandAttachment,f;JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyDynamicsAudioProcessorEditor)};
