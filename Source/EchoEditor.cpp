#include "EchoEditor.h"

namespace
{
void configureLabel (juce::Label& label, const juce::String& text, juce::Colour colour, juce::Justification justification = juce::Justification::centred)
{
    label.setText (text, juce::dontSendNotification);
    label.setColour (juce::Label::textColourId, colour);
    label.setJustificationType (justification);
}
}

BuzzyEchoAudioProcessorEditor::BuzzyEchoAudioProcessorEditor (BuzzyEchoAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setResizable (true, true);
    setSize (680, 360);
    getConstrainer()->setSizeLimits (520, 280, 1200, 760);
    buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
    configureLabel (title, "BUZZY BEATS", buzzy::ui::colour (buzzy::ui::primaryText), juce::Justification::left);
    addAndMakeVisible (presetMenu);
    title.setFont (juce::Font (juce::Font::getDefaultSansSerifFontName(), 22.0f, juce::Font::bold));
    configureLabel (subtitle, "BUZZY ECHO  /  More Sound. Less CPU.", buzzy::ui::colour (buzzy::ui::secondaryText), juce::Justification::left);
    configureLabel (delayLabel, "DELAY", buzzy::ui::colour (buzzy::ui::secondaryText));
    configureLabel (feedbackLabel, "FEEDBACK", buzzy::ui::colour (buzzy::ui::secondaryText));
    configureLabel (mixLabel, "MIX", buzzy::ui::colour (buzzy::ui::secondaryText));
    configureLabel (inputLabel, "INPUT", buzzy::ui::colour (buzzy::ui::secondaryText));
    configureLabel (outputLabel, "OUTPUT", buzzy::ui::colour (buzzy::ui::secondaryText));
    delayKnob.setRange (1.0, 2000.0, 0.1);
    delayKnob.setNumDecimalPlacesToDisplay (1);
    feedbackKnob.setRange (0.0, 0.98, 0.001);
    feedbackKnob.setNumDecimalPlacesToDisplay (1);
    mixKnob.setRange (0.0, 1.0, 0.001);
    mixKnob.setNumDecimalPlacesToDisplay (1);
    juce::Component* components[] { &title, &subtitle, &delayLabel, &feedbackLabel, &mixLabel, &inputLabel, &outputLabel,
                                     &delayKnob, &feedbackKnob, &mixKnob, &inputMeter, &outputMeter,
                                     &pingPongButton, &syncButton, &bypassButton, &visualizer };
    for (auto* component : components)
        addAndMakeVisible (component);
    delayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "delay", delayKnob);
    feedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "feedback", feedbackKnob);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "mix", mixKnob);
    pingPongAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "ping_pong", pingPongButton);
    syncAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "sync", syncButton);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypassButton);
    startTimerHz (30);
}

void BuzzyEchoAudioProcessorEditor::paint (juce::Graphics& g)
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

void BuzzyEchoAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (30);
    title.setBounds (area.removeFromTop (28));
    presetMenu.setBounds (getWidth() - 250, 30, 180, 26);
    subtitle.setBounds (area.removeFromTop (22));
    area.removeFromTop (12);
    auto meters = area.removeFromLeft (48);
    inputLabel.setBounds (meters.removeFromTop (20));
    inputMeter.setBounds (meters.reduced (14, 0));
    auto rightMeters = area.removeFromRight (48);
    outputLabel.setBounds (rightMeters.removeFromTop (20));
    outputMeter.setBounds (rightMeters.reduced (14, 0));
    auto buttons = area.removeFromBottom (28);
    bypassButton.setBounds (buttons.removeFromRight (86));
    syncButton.setBounds (buttons.removeFromRight (64));
    pingPongButton.setBounds (buttons.removeFromRight (100));
    auto controls = area.reduced (8, 0);
    visualizer.setBounds (controls.removeFromTop (72));
    controls.removeFromTop (8);
    auto first = controls.removeFromLeft (controls.getWidth() / 3);
    auto second = controls.removeFromLeft (controls.getWidth() / 2);
    delayLabel.setBounds (first.removeFromBottom (20));
    delayKnob.setBounds (first.reduced (4));
    feedbackLabel.setBounds (second.removeFromBottom (20));
    feedbackKnob.setBounds (second.reduced (4));
    mixLabel.setBounds (controls.removeFromBottom (20));
    mixKnob.setBounds (controls.reduced (4));
}

void BuzzyEchoAudioProcessorEditor::timerCallback()
{
    inputMeter.setLevel (processor.inputLevel.load (std::memory_order_relaxed));
    outputMeter.setLevel (processor.outputLevel.load (std::memory_order_relaxed));
    visualizer.repaint();
}
