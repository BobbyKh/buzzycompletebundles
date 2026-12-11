#pragma once

#include "TuneProcessor.h"
#include <BuzzyCore/DesignSystem.h>
#include <BuzzyCore/RotaryKnob.h>
#include <BuzzyCore/PresetMenu.h>
#include <BuzzyCore/Visualizer.h>
#include <cmath>

class BuzzyTuneMeter final : public juce::Component
{
public:
    explicit BuzzyTuneMeter (BuzzyTuneAudioProcessor& p) : processor (p) {}

    void paint (juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour (buzzy::ui::colour (buzzy::ui::primaryBackground));
        g.fillRoundedRectangle (bounds, 6.0f);

        const auto confidence = processor.detectionConfidence();
        const auto cents = juce::jlimit (-50.0f, 50.0f, processor.detectedCents());
        const auto centreX = bounds.getCentreX();
        const auto meterY = bounds.getY() + 58.0f;
        const auto meterLeft = bounds.getX() + 28.0f;
        const auto meterWidth = bounds.getWidth() - 56.0f;

        g.setColour (buzzy::ui::colour (buzzy::ui::secondaryText));
        g.setFont (14.0f);
        const auto frequency = processor.detectedFrequency();
        const auto note = frequency > 0.0f ? noteName (processor.detectedNote()) : juce::String ("--");
        g.drawText (frequency > 0.0f ? note : "NO PITCH", 16, 10, getWidth() - 32, 22, juce::Justification::centred);
        g.setFont (11.0f);
        g.drawText (frequency > 0.0f ? juce::String (frequency, 1) + " Hz" : "Sing or play a monophonic source", 16, 31, getWidth() - 32, 18, juce::Justification::centred);

        g.setColour (buzzy::ui::colour (buzzy::ui::secondaryText).withAlpha (0.35f));
        g.fillRoundedRectangle (meterLeft, meterY - 3.0f, meterWidth, 6.0f, 3.0f);
        for (int centsMark : { -50, -25, 0, 25, 50 })
        {
            const auto x = centreX + static_cast<float> (centsMark) / 50.0f * (meterWidth * 0.5f);
            g.fillRect (x - 1.0f, meterY - (centsMark == 0 ? 13.0f : 8.0f), 2.0f, centsMark == 0 ? 26.0f : 16.0f);
        }

        if (confidence > 0.0f)
        {
            const auto markerX = centreX + cents / 50.0f * (meterWidth * 0.5f);
            g.setColour (buzzy::ui::colour (buzzy::ui::primaryAccent));
            g.fillEllipse (markerX - 7.0f, meterY - 7.0f, 14.0f, 14.0f);
        }

        g.setColour (buzzy::ui::colour (buzzy::ui::secondaryText));
        g.setFont (10.0f);
        g.drawText ("-50", static_cast<int> (meterLeft - 12.0f), static_cast<int> (meterY + 12.0f), 30, 14, juce::Justification::centred);
        g.drawText ("FLAT", static_cast<int> (meterLeft - 22.0f), static_cast<int> (meterY + 25.0f), 44, 14, juce::Justification::centred);
        g.drawText ("0", static_cast<int> (centreX - 15.0f), static_cast<int> (meterY + 12.0f), 30, 14, juce::Justification::centred);
        g.drawText ("IN TUNE", static_cast<int> (centreX - 30.0f), static_cast<int> (meterY + 25.0f), 60, 14, juce::Justification::centred);
        g.drawText ("+50", static_cast<int> (meterLeft + meterWidth - 18.0f), static_cast<int> (meterY + 12.0f), 36, 14, juce::Justification::centred);
        g.drawText ("SHARP", static_cast<int> (meterLeft + meterWidth - 22.0f), static_cast<int> (meterY + 25.0f), 44, 14, juce::Justification::centred);
        g.drawText ("LATENCY  " + juce::String (processor.latencyMilliseconds(), 1) + " ms", 12, getHeight() - 38, getWidth() - 24, 14, juce::Justification::centredRight);
        const auto inputDb = dbText (processor.inputLevel());
        const auto outputDb = dbText (processor.outputLevel());
        g.drawText ("IN  " + inputDb + " dBFS     OUT  " + outputDb + " dBFS", 12, getHeight() - 22, getWidth() - 24, 14, juce::Justification::centredLeft);
    }

private:
    static juce::String noteName (float relativeToA)
    {
        static constexpr const char* names[] { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
        const auto midi = static_cast<int> (std::round (relativeToA)) + 69;
        return juce::String (names[(midi % 12 + 12) % 12]) + juce::String (midi / 12 - 1);
    }

    static juce::String dbText (float level)
    {
        if (level <= 1.0e-6f)
            return "-inf";
        return juce::String (juce::Decibels::gainToDecibels (level), 1);
    }

    BuzzyTuneAudioProcessor& processor;
};

class BuzzyTuneAudioProcessorEditor final : public juce::AudioProcessorEditor
                                        , private juce::Timer
{
public:
    explicit BuzzyTuneAudioProcessorEditor (BuzzyTuneAudioProcessor& p)
        : AudioProcessorEditor (&p), processor (p)
    {
        setResizable (true, true);
        setSize (760, 540);
        getConstrainer()->setSizeLimits (620, 460, 1200, 860);
        buzzy::ui::applyBaseLookAndFeel (getLookAndFeel());
        title.setText ("BUZZY TUNE", juce::dontSendNotification);
        title.setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::primaryText));
        note.setText ("YIN monophonic correction with Signalsmith pitch, time and formant processing.", juce::dontSendNotification);
        note.setColour (juce::Label::textColourId, buzzy::ui::colour (buzzy::ui::secondaryText));
        addAndMakeVisible (title);
        addAndMakeVisible (presetMenu);
        addAndMakeVisible (note);
        for (auto* knob : { &amount, &speed, &humanize, &shift, &stretch, &formant, &harmony })
            addAndMakeVisible (*knob);
        addAndMakeVisible (reference);
        addAndMakeVisible (key);
        addAndMakeVisible (scale);
        addAndMakeVisible (harmonyInterval);
        addAndMakeVisible (bypass);
        addAndMakeVisible (meter);
        addAndMakeVisible (visualizer);
        key.addItemList (juce::StringArray { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 1);
        scale.addItemList (juce::StringArray { "Chromatic", "Major", "Minor" }, 1);
        harmonyInterval.addItemList (juce::StringArray { "Third", "Fourth", "Fifth", "Octave" }, 1);
        key.setTextWhenNothingSelected ("KEY");
        scale.setTextWhenNothingSelected ("SCALE");
        harmonyInterval.setTextWhenNothingSelected ("HARMONY");
        amount.setParameterLabel ("CORRECTION");
        reference.setParameterLabel ("REFERENCE");
        speed.setParameterLabel ("SPEED");
        humanize.setParameterLabel ("HUMANIZE");
        shift.setParameterLabel ("SHIFT");
        stretch.setParameterLabel ("TIME");
        formant.setParameterLabel ("FORMANT");
        harmony.setParameterLabel ("HARMONY");
        amountAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "correction_amount", amount);
        referenceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "reference_hz", reference);
        speedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "retune_speed", speed);
        humanizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "humanize", humanize);
        shiftAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "pitch_shift", shift);
        stretchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "time_stretch", stretch);
        formantAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "formant_preserve", formant);
        harmonyAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, "harmony", harmony);
        keyAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (processor.parameters, "key", key);
        scaleAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (processor.parameters, "scale", scale);
        harmonyIntervalAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (processor.parameters, "harmony_interval", harmonyInterval);
        bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.parameters, "bypass", bypass);
        startTimerHz (30);
    }

    ~BuzzyTuneAudioProcessorEditor() override { stopTimer(); }

    void paint (juce::Graphics& g) override { g.fillAll (buzzy::ui::colour (buzzy::ui::primaryBackground)); g.setColour (buzzy::ui::colour (buzzy::ui::secondaryBackground)); g.fillRoundedRectangle (getLocalBounds().reduced (16).toFloat(), 8.0f); }

    void resized() override
    {
        auto area = getLocalBounds().reduced (30);
        title.setBounds (area.removeFromTop (28));
        presetMenu.setBounds (getWidth() - 250, 30, 180, 26);
        note.setBounds (area.removeFromTop (24));
        auto selectors = area.removeFromTop (32);
        key.setBounds (selectors.removeFromLeft (120));
        scale.setBounds (selectors.removeFromLeft (140));
        harmonyInterval.setBounds (selectors.removeFromLeft (140));
        bypass.setBounds (selectors.removeFromRight (90));
        meter.setBounds (area.removeFromTop (112).reduced (4));
        visualizer.setBounds (area.removeFromTop (86).reduced (4));
        auto row = area.reduced (4);
        juce::Slider* knobs[] { &amount, &reference, &speed, &humanize, &shift, &stretch, &formant, &harmony };
        const auto width = row.getWidth() / 8;
        for (auto* knob : knobs)
            knob->setBounds (row.removeFromLeft (width).reduced (4));
    }

    void timerCallback() override { meter.repaint(); visualizer.repaint(); }

private:
    BuzzyTuneAudioProcessor& processor;
    buzzy::ui::PresetMenu presetMenu { processor.parameters, "Buzzy Tune" };
    buzzy::ui::RotaryKnob amount, reference, speed, humanize, shift, stretch, formant, harmony;
    juce::ComboBox key, scale, harmonyInterval;
    BuzzyTuneMeter meter { processor };
    buzzy::ui::Visualizer visualizer;
    juce::ToggleButton bypass { "BYPASS" };
    juce::Label title, note;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> amountAttachment, referenceAttachment, speedAttachment, humanizeAttachment, shiftAttachment, stretchAttachment, formantAttachment, harmonyAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> keyAttachment, scaleAttachment, harmonyIntervalAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BuzzyTuneAudioProcessorEditor)
};
