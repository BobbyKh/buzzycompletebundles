#include "PluginEditor.h"
#include <BuzzyCore/DesignSystem.h>

BuzzyGainAudioProcessorEditor::BuzzyGainAudioProcessorEditor (BuzzyGainAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setResizable (true, true);
    setSize (520, 330);
    setConstrainer (new juce::ComponentBoundsConstrainer());
    getConstrainer()->setSizeLimits (420, 260, 1040, 700);
    buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
    gainKnob.setRange (0.0, 24.0, 0.01);
    gainKnob.setNumDecimalPlacesToDisplay (1);
    gainKnob.setParameterLabel ("GAIN");

    title.setText ("BUZZY BEATS", juce::dontSendNotification);
    title.setFont (juce::Font (juce::Font::getDefaultSansSerifFontName(), 22.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::primaryText));
    addAndMakeVisible (title);
    addAndMakeVisible (presetMenu);
    subtitle.setText ("More Sound. Less CPU.", juce::dontSendNotification);
    subtitle.setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::secondaryText));
    addAndMakeVisible (subtitle);
    gainLabel.setText ("GAIN", juce::dontSendNotification);
    gainLabel.setJustificationType (juce::Justification::centred);
    gainLabel.setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::secondaryText));
    addAndMakeVisible (gainLabel);
    inputLabel.setText ("INPUT", juce::dontSendNotification);
    inputLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (inputLabel);
    outputLabel.setText ("OUTPUT", juce::dontSendNotification);
    outputLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (outputLabel);
    addAndMakeVisible (gainKnob);
    addAndMakeVisible (inputMeter);
    addAndMakeVisible (outputMeter);
    addAndMakeVisible (visualizer);
    addAndMakeVisible (bypassButton);
    gainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "gain", gainKnob);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypassButton);
    startTimerHz (30);
}

void BuzzyGainAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (buzzy::ui::colour (buzzy::ui::primaryBackground));
    auto panel = getLocalBounds().reduced (16).toFloat();
    g.setColour (buzzy::ui::colour (buzzy::ui::secondaryBackground));
    g.fillRoundedRectangle (panel, 8.0f);
    g.setColour (buzzy::ui::colour (buzzy::ui::borderColour));
    g.drawRoundedRectangle (panel, 8.0f, 1.0f);
    g.setColour (buzzy::ui::colour (buzzy::ui::accentMuted));
    g.fillRect (panel.getX(), panel.getY(), panel.getWidth(), 3.0f);
}

void BuzzyGainAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (30);
    title.setBounds (area.removeFromTop (28));
    presetMenu.setBounds (getWidth() - 250, 30, 180, 26);
    subtitle.setBounds (area.removeFromTop (22));
    area.removeFromTop (12);
    auto controls = area.reduced (10);
    auto left = controls.removeFromLeft (50);
    inputLabel.setBounds (left.removeFromTop (24));
    inputMeter.setBounds (left.reduced (16, 2));
    auto right = controls.removeFromRight (50);
    outputLabel.setBounds (right.removeFromTop (24));
    outputMeter.setBounds (right.reduced (16, 2));
    auto centre = controls.reduced (20, 0);
    visualizer.setBounds (centre.removeFromTop (72));
    gainLabel.setBounds (centre.removeFromBottom (24));
    gainKnob.setBounds (centre.reduced (4));
    bypassButton.setBounds (getWidth() - 110, 30, 78, 24);
}

void BuzzyGainAudioProcessorEditor::timerCallback()
{
    inputMeter.setLevel (processor.inputLevel.load (std::memory_order_relaxed));
    outputMeter.setLevel (processor.outputLevel.load (std::memory_order_relaxed));
    visualizer.repaint();
}
