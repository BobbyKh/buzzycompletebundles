#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>
#include <utility>

namespace buzzy::ui
{
class PresetMenu final : public juce::Component
{
public:
    PresetMenu (juce::AudioProcessorValueTreeState& state, juce::String product)
        : parameters (state), productName (std::move (product))
    {
        menu.addItemList (juce::StringArray { "MANUAL", "VOCAL PRESENCE", "SPOTIFY STREAM", "APPLE MUSIC", "YOUTUBE", "TIKTOK", "PODCAST VOICE" }, 1);
        menu.setSelectedId (1, juce::dontSendNotification);
        if (const auto saved = state.state.getProperty ("buzzyPreset"); saved.isString())
            menu.setText (saved.toString(), juce::dontSendNotification);
        menu.onChange = [this] { applySelectedPreset(); };
        addAndMakeVisible (menu);
    }

    void resized() override { menu.setBounds (getLocalBounds()); }

private:
    void setValue (const char* id, float value)
    {
        if (auto* parameter = parameters.getParameter (id))
            parameter->setValueNotifyingHost (parameter->convertTo0to1 (value));
    }

    void setBool (const char* id, bool value)
    {
        if (auto* parameter = parameters.getParameter (id))
            parameter->setValueNotifyingHost (value ? 1.0f : 0.0f);
    }

    void applySelectedPreset()
    {
        const auto preset = menu.getSelectedId();
        parameters.state.setProperty ("buzzyPreset", menu.getText(), nullptr);
        if (preset == 1)
            return;

        if (productName == "Buzzy EQ")
        {
            if (preset == 2) { setValue ("low", -1.5f); setValue ("low_mid", -2.0f); setValue ("mid", 2.5f); setValue ("high_mid", 1.5f); setValue ("high", 2.0f); }
            if (preset == 3) { setValue ("low", -1.0f); setValue ("low_mid", -1.0f); setValue ("mid", 1.0f); setValue ("high_mid", 1.0f); setValue ("high", 1.5f); }
            if (preset == 4) { setValue ("low", -1.0f); setValue ("low_mid", -1.5f); setValue ("mid", 0.5f); setValue ("high_mid", 1.0f); setValue ("high", 1.0f); }
            if (preset == 5) { setValue ("low", 1.0f); setValue ("low_mid", -1.0f); setValue ("mid", 1.5f); setValue ("high_mid", 1.5f); setValue ("high", 1.0f); }
            if (preset == 6) { setValue ("low", 1.5f); setValue ("low_mid", -2.0f); setValue ("mid", 1.0f); setValue ("high_mid", 2.0f); setValue ("high", 2.0f); }
            if (preset == 7) { setValue ("low", -2.0f); setValue ("low_mid", -2.0f); setValue ("mid", 2.0f); setValue ("high_mid", 1.0f); setValue ("high", -1.0f); }
        }
        else if (productName == "Buzzy Dynamics")
        {
            setValue ("threshold", preset == 7 ? -22.0f : -18.0f);
            setValue ("ratio", preset == 2 ? 3.0f : 2.0f);
            setValue ("attack", preset == 6 ? 4.0f : 12.0f);
            setValue ("release", preset == 7 ? 180.0f : 120.0f);
            setValue ("makeup", preset == 7 ? 3.0f : 1.5f);
            setBool ("multiband", preset == 3 || preset == 4 || preset == 5 || preset == 6);
        }
        else if (productName == "Buzzy Tune")
        {
            setValue ("correction_amount", preset == 2 ? 0.65f : 0.45f);
            setValue ("retune_speed", preset == 6 ? 0.85f : 0.55f);
            setValue ("humanize", preset == 2 ? 0.3f : 0.15f);
            setValue ("formant_preserve", 1.0f);
        }
        else if (productName == "Buzzy Gain")
            setValue ("gain", preset == 7 ? 2.0f : 1.0f);
        else if (productName == "Buzzy Echo")
        {
            setValue ("delay", preset == 6 ? 0.35f : 0.22f);
            setValue ("feedback", preset == 7 ? 0.28f : 0.2f);
            setValue ("mix", preset == 2 ? 0.16f : 0.12f);
        }
        else if (productName == "Buzzy Space")
        {
            setValue ("room_size", preset == 7 ? 0.42f : 0.3f);
            setValue ("damping", 0.55f);
            setValue ("width", preset == 6 ? 0.8f : 0.65f);
            setValue ("mix", preset == 7 ? 0.18f : 0.12f);
        }
        else if (productName == "Buzzy Complete")
        {
            setValue ("gain", preset == 7 ? 0.55f : 0.42f);
            setValue ("tone", preset == 2 ? 0.62f : 0.5f);
            setValue ("compression", preset == 7 ? 0.55f : 0.4f);
            setValue ("space", preset == 7 ? 0.2f : 0.12f);
        }
    }

    juce::AudioProcessorValueTreeState& parameters;
    juce::String productName;
    juce::ComboBox menu;
};
}
