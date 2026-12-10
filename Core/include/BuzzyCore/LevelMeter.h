#pragma once

#include "DesignSystem.h"

namespace buzzy::ui
{
class LevelMeter final : public juce::Component
{
public:
    void setLevel (float newLevel) noexcept
    {
        level = juce::jlimit (0.0f, 1.0f, newLevel);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour (colour (controlBackground));
        g.fillRoundedRectangle (bounds, 3.0f);
        auto fill = bounds.withTop (bounds.getBottom() - bounds.getHeight() * level);
        g.setColour (colour (level > 0.9f ? accentHover : primaryAccent));
        g.fillRoundedRectangle (fill, 3.0f);
        g.setColour (colour (borderColour));
        g.drawRoundedRectangle (bounds, 3.0f, 1.0f);
    }

private:
    float level = 0.0f;
};
}
