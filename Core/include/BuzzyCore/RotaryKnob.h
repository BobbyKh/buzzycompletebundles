#pragma once

#include "DesignSystem.h"

namespace buzzy::ui
{
class RotaryKnob final : public juce::Slider
{
public:
    RotaryKnob()
    {
        setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
        setRange (-60.0, 12.0, 0.01);
        setDoubleClickReturnValue (true, 0.0);
        setColour (juce::Slider::rotarySliderFillColourId, colour (primaryAccent));
        setColour (juce::Slider::rotarySliderOutlineColourId, colour (borderColour));
        setColour (juce::Slider::textBoxTextColourId, colour (primaryText));
        setColour (juce::Slider::textBoxBackgroundColourId, colour (controlBackground));
        setColour (juce::Slider::textBoxOutlineColourId, colour (borderColour));
    }
};
}
