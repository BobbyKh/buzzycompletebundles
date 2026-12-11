#pragma once
#include "UtilityProcessor.h"
#include <BuzzyCore/LevelMeter.h>
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/Visualizer.h>

class BuzzyUtilityAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BuzzyUtilityAudioProcessorEditor (BuzzyUtilityAudioProcessor& p) : AudioProcessorEditor (&p), processor (p)
    {
        setSize (720, 340);
        buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
        for (auto* knob : { &first, &second, &third, &fourth }) addAndMakeVisible (*knob);
        addAndMakeVisible (input); addAndMakeVisible (output); addAndMakeVisible (bypass); addAndMakeVisible (visualizer);
        first.setParameterLabel ("AMOUNT"); second.setParameterLabel ("TONE / FREQ"); third.setParameterLabel ("THRESHOLD"); fourth.setParameterLabel ("MIX / OUTPUT");
#if BUZZY_UTILITY_MODE == 1
        first.setParameterLabel ("REDUCTION"); second.setParameterLabel ("SIBILANCE FREQ"); third.setParameterLabel ("THRESHOLD"); fourth.setParameterLabel ("MIX");
#elif BUZZY_UTILITY_MODE == 3
        first.setParameterLabel ("CEILING"); second.setParameterLabel ("RELEASE"); third.setParameterLabel ("UNUSED"); fourth.setParameterLabel ("LOOKAHEAD");
#elif BUZZY_UTILITY_MODE == 5
        first.setParameterLabel ("WIDTH"); second.setParameterLabel ("MID"); third.setParameterLabel ("SIDE"); fourth.setParameterLabel ("BALANCE");
#endif
        a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "amount", first);
        b = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "frequency", second);
        c = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "threshold", third);
        d = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "mix", fourth);
        bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypass);
        startTimerHz (30);
    }
    void paint (juce::Graphics& g) override { g.fillAll (buzzy::ui::colour (buzzy::ui::primaryBackground)); g.setColour (buzzy::ui::colour (buzzy::ui::secondaryBackground)); g.fillRoundedRectangle (getLocalBounds().reduced (16).toFloat(), 8.0f); g.setColour (buzzy::ui::colour (buzzy::ui::primaryText)); g.drawText (processor.getName(), 30, 24, 360, 24, juce::Justification::left); }
    void resized() override { auto area = getLocalBounds().reduced (30); area.removeFromTop (34); visualizer.setBounds (area.removeFromTop (86)); auto l = area.removeFromLeft (32); input.setBounds (l); auto r = area.removeFromRight (32); output.setBounds (r); bypass.setBounds (area.removeFromBottom (26).removeFromRight (85)); const auto w = area.getWidth() / 4; for (auto* knob : { &first, &second, &third, &fourth }) knob->setBounds (area.removeFromLeft (w).reduced (5)); }
private:
    void timerCallback() override { input.setLevel (processor.inputLevel.load()); output.setLevel (processor.outputLevel.load()); visualizer.repaint(); }
    BuzzyUtilityAudioProcessor& processor;
    buzzy::ui::RotaryKnob first, second, third, fourth;
    buzzy::ui::LevelMeter input, output;
    buzzy::ui::Visualizer visualizer;
    juce::ToggleButton bypass { "BYPASS" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> a, b, c, d;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
};
