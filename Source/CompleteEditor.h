#pragma once
#include "CompleteProcessor.h"
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/LevelMeter.h>
class BuzzyCompleteAudioProcessorEditor final:public juce::AudioProcessorEditor,private juce::Timer{public:explicit BuzzyCompleteAudioProcessorEditor(BuzzyCompleteAudioProcessor&p);void paint(juce::Graphics&)override;void resized()override;private:void timerCallback()override;BuzzyCompleteAudioProcessor&processor;buzzy::ui::RotaryKnob gain,tone,compression,space;buzzy::ui::LevelMeter in,out;juce::ToggleButton bypass{"BYPASS"};std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>a,b,c,d;std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>e;JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuzzyCompleteAudioProcessorEditor)};
