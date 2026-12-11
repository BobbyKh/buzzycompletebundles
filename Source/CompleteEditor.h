#pragma once
#include "CompleteProcessor.h"
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/PresetMenu.h>
class BuzzyCompleteAudioProcessorEditor final:public juce::AudioProcessorEditor,private juce::Timer{public:explicit BuzzyCompleteAudioProcessorEditor(BuzzyCompleteAudioProcessor&p);void paint(juce::Graphics&)override;void resized()override;private:void timerCallback()override;BuzzyCompleteAudioProcessor&processor;buzzy::ui::PresetMenu presetMenu{processor.parameters,"Buzzy Complete"};buzzy::ui::RotaryKnob gain,tone,compression,space,deesser,noiseGate,noiseReduction;buzzy::ui::LevelMeter in,out;juce::ToggleButton bypass{"BYPASS"};std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>a,b,c,d,deesserAttachment,gateAttachment,reductionAttachment;std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>e;JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyCompleteAudioProcessorEditor)};
