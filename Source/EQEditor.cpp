#include "EQEditor.h"
#include <BuzzyCore/DesignSystem.h>
#include <cmath>

BuzzyEQAudioProcessorEditor::BuzzyEQAudioProcessorEditor (BuzzyEQAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setResizable (true, true);
    setSize (860, 520);
    getConstrainer()->setSizeLimits (680, 420, 1400, 900);
    buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
    title.setText ("BUZZY BEATS", juce::dontSendNotification);
    title.setFont ({ juce::Font::getDefaultSansSerifFontName(), 22.0f, juce::Font::bold });
    subtitle.setText ("BUZZY EQ  /  Five-band surgical tone shaping", juce::dontSendNotification);
    for (auto* label : { &title, &subtitle })
    {
        label->setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::primaryText));
        addAndMakeVisible (*label);
    }
    addAndMakeVisible (presetMenu);

    low.setParameterLabel ("LOW");
    lowMid.setParameterLabel ("LOW MID");
    mid.setParameterLabel ("MID");
    highMid.setParameterLabel ("HIGH MID");
    high.setParameterLabel ("HIGH");
    inputGain.setParameterLabel ("INPUT");
    outputGain.setParameterLabel ("OUTPUT");
    inputGain.setRange (-24.0, 24.0, .01);
    outputGain.setRange (-24.0, 24.0, .01);

    juce::Component* components[] { &low, &lowMid, &mid, &highMid, &high, &inputGain, &outputGain, &in, &out, &bypass };
    for (auto* component : components)
        addAndMakeVisible (*component);

    a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "low", low);
    lowMidAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "low_mid", lowMid);
    b = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "mid", mid);
    highMidAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "high_mid", highMid);
    c = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "high", high);
    inputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "input_gain", inputGain);
    outputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "output_gain", outputGain);
    d = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypass);
    startTimerHz (30);
}

void BuzzyEQAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (buzzy::ui::colour (buzzy::ui::primaryBackground));
    auto panel = getLocalBounds().reduced (16).toFloat();
    g.setColour (buzzy::ui::colour (buzzy::ui::secondaryBackground));
    g.fillRoundedRectangle (panel, 8.0f);
    g.setColour (buzzy::ui::colour (buzzy::ui::borderColour));
    g.drawRoundedRectangle (panel, 8.0f, 1.0f);

    auto graph = graphArea.toFloat();
    g.setColour (buzzy::ui::colour (buzzy::ui::controlBackground));
    g.fillRoundedRectangle (graph, 6.0f);
    g.setColour (buzzy::ui::colour (buzzy::ui::borderColour));
    g.drawRoundedRectangle (graph, 6.0f, 1.0f);
    g.setColour (buzzy::ui::colour (buzzy::ui::secondaryText));
    for (int i = 1; i < 5; ++i)
        g.drawVerticalLine (static_cast<int> (graph.getX() + graph.getWidth() * i / 5.0f), graph.getY(), graph.getBottom());
    for (int i = 1; i < 4; ++i)
        g.drawHorizontalLine (static_cast<int> (graph.getY() + graph.getHeight() * i / 4.0f), graph.getX(), graph.getRight());

    juce::Path curve;
    for (int i = 0; i <= 160; ++i)
    {
        const auto position = i / 160.0f;
        const auto frequency = 20.0f * std::pow (1000.0f, position);
        const auto lowGain = processor.parameters.getRawParameterValue ("low")->load();
        const auto lowMidGain = processor.parameters.getRawParameterValue ("low_mid")->load();
        const auto midGain = processor.parameters.getRawParameterValue ("mid")->load();
        const auto highMidGain = processor.parameters.getRawParameterValue ("high_mid")->load();
        const auto highGain = processor.parameters.getRawParameterValue ("high")->load();
        const auto response = lowGain * std::exp (-frequency / 260.0f)
                            + lowMidGain * std::exp (-std::abs (std::log (frequency / 250.0f)) * 4.0f)
                            + midGain * std::exp (-std::abs (std::log (frequency / 1000.0f)) * 3.0f)
                            + highMidGain * std::exp (-std::abs (std::log (frequency / 4000.0f)) * 4.0f)
                            + highGain * (1.0f - std::exp (-frequency / 3200.0f));
        const auto x = graph.getX() + position * graph.getWidth();
        const auto y = graph.getCentreY() - juce::jlimit (-18.0f, 18.0f, response) * (graph.getHeight() / 44.0f);
        if (i == 0) curve.startNewSubPath (x, y); else curve.lineTo (x, y);
    }
    g.setColour (buzzy::ui::colour (buzzy::ui::primaryAccent));
    g.strokePath (curve, juce::PathStrokeType (2.5f));
    g.setColour (buzzy::ui::colour (buzzy::ui::secondaryText));
    g.setFont (11.0f);
    g.drawText ("20 Hz", graph.getX() + 8.0f, graph.getBottom() - 20.0f, 60, 16, juce::Justification::left);
    g.drawText ("20 kHz", graph.getRight() - 68.0f, graph.getBottom() - 20.0f, 60, 16, juce::Justification::right);
    g.drawText ("+18 dB", graph.getX() + 8.0f, graph.getY() + 6.0f, 60, 16, juce::Justification::left);
    g.drawText ("-18 dB", graph.getX() + 8.0f, graph.getBottom() - 38.0f, 60, 16, juce::Justification::left);
}

void BuzzyEQAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (30);
    title.setBounds (area.removeFromTop (28));
    presetMenu.setBounds (getWidth() - 250, 30, 180, 26);
    subtitle.setBounds (area.removeFromTop (24));
    graphArea = area.removeFromTop (190);
    area.removeFromTop (14);
    auto leftMeter = area.removeFromLeft (42);
    in.setBounds (leftMeter);
    auto rightMeter = area.removeFromRight (42);
    out.setBounds (rightMeter);
    bypass.setBounds (area.removeFromBottom (26).removeFromRight (80));
    auto width = area.getWidth() / 7;
    juce::Slider* knobs[] { &inputGain, &low, &lowMid, &mid, &highMid, &high, &outputGain };
    for (auto* knob : knobs)
        knob->setBounds (area.removeFromLeft (width).reduced (6));
    repaint();
}

void BuzzyEQAudioProcessorEditor::timerCallback()
{
    in.setLevel (processor.inputLevel.load());
    out.setLevel (processor.outputLevel.load());
    repaint (graphArea);
}
