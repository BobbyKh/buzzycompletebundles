#include "SpaceEditor.h"

namespace
{
void label (juce::Label& target, const juce::String& text, juce::Colour colour, juce::Justification justification = juce::Justification::centred)
{
    target.setText (text, juce::dontSendNotification);
    target.setColour (juce::Label::textColourId, colour);
    target.setJustificationType (justification);
}
}

BuzzySpaceAudioProcessorEditor::BuzzySpaceAudioProcessorEditor (BuzzySpaceAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setResizable (true, true);
    setSize (760, 380);
    getConstrainer()->setSizeLimits (600, 300, 1320, 800);
    buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
    const auto primary = buzzy::ui::colour (buzzy::ui::primaryText);
    const auto secondary = buzzy::ui::colour (buzzy::ui::secondaryText);
    label (title, "BUZZY BEATS", primary, juce::Justification::left);
    addAndMakeVisible (presetMenu);
    title.setFont (juce::Font (juce::Font::getDefaultSansSerifFontName(), 22.0f, juce::Font::bold));
    label (subtitle, "BUZZY SPACE  /  More Sound. Less CPU.", secondary, juce::Justification::left);
    label (preDelayLabel, "PRE DELAY", secondary);
    label (roomSizeLabel, "ROOM", secondary);
    label (dampingLabel, "DAMPING", secondary);
    label (widthLabel, "WIDTH", secondary);
    label (mixLabel, "MIX", secondary);
    label (inputLabel, "INPUT", secondary);
    label (outputLabel, "OUTPUT", secondary);
    preDelayKnob.setRange (0.0, 200.0, 0.1);
    roomSizeKnob.setRange (0.0, 1.0, 0.001);
    dampingKnob.setRange (0.0, 1.0, 0.001);
    widthKnob.setRange (0.0, 1.0, 0.001);
    mixKnob.setRange (0.0, 1.0, 0.001);
    juce::Component* components[] { &title, &subtitle, &preDelayLabel, &roomSizeLabel, &dampingLabel, &widthLabel, &mixLabel,
                                     &inputLabel, &outputLabel, &preDelayKnob, &roomSizeKnob, &dampingKnob, &widthKnob, &mixKnob,
                                     &inputMeter, &outputMeter, &bypassButton, &visualizer };
    for (auto* component : components)
        addAndMakeVisible (component);
    preDelayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "pre_delay", preDelayKnob);
    roomSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "room_size", roomSizeKnob);
    dampingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "damping", dampingKnob);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "width", widthKnob);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "mix", mixKnob);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypassButton);
    startTimerHz (30);
}

void BuzzySpaceAudioProcessorEditor::paint (juce::Graphics& g)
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

void BuzzySpaceAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (30);
    title.setBounds (area.removeFromTop (28));
    presetMenu.setBounds (getWidth() - 250, 30, 180, 26);
    subtitle.setBounds (area.removeFromTop (22));
    area.removeFromTop (12);
    auto meters = area.removeFromLeft (48);
    inputLabel.setBounds (meters.removeFromTop (20));
    inputMeter.setBounds (meters.reduced (14, 0));
    auto output = area.removeFromRight (48);
    outputLabel.setBounds (output.removeFromTop (20));
    outputMeter.setBounds (output.reduced (14, 0));
    bypassButton.setBounds (area.removeFromBottom (26).removeFromRight (84));
    auto controls = area.reduced (8, 0);
    visualizer.setBounds (controls.removeFromTop (72));
    controls.removeFromTop (8);
    const auto width = controls.getWidth() / 5;
    auto place = [&controls, width] (juce::Slider& knob, juce::Label& caption)
    {
        auto column = controls.removeFromLeft (width);
        caption.setBounds (column.removeFromBottom (20));
        knob.setBounds (column.reduced (3));
    };
    place (preDelayKnob, preDelayLabel);
    place (roomSizeKnob, roomSizeLabel);
    place (dampingKnob, dampingLabel);
    place (widthKnob, widthLabel);
    place (mixKnob, mixLabel);
}

void BuzzySpaceAudioProcessorEditor::timerCallback()
{
    inputMeter.setLevel (processor.inputLevel.load (std::memory_order_relaxed));
    outputMeter.setLevel (processor.outputLevel.load (std::memory_order_relaxed));
    visualizer.repaint();
}
