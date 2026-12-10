#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace buzzy::ui
{
inline constexpr juce::uint32 primaryAccent = 0xfffdc700;
inline constexpr juce::uint32 primaryBackground = 0xff101116;
inline constexpr juce::uint32 secondaryBackground = 0xff181a20;
inline constexpr juce::uint32 controlBackground = 0xff22242a;
inline constexpr juce::uint32 primaryText = 0xffffffff;
inline constexpr juce::uint32 secondaryText = 0xffa0a0a0;
inline constexpr juce::uint32 lightBackground = 0xfff5f5f2;
inline constexpr juce::uint32 borderColour = 0xff303238;
inline constexpr juce::uint32 accentMuted = 0xff292510;
inline constexpr juce::uint32 accentHover = 0xffe0a900;

inline juce::Colour colour (juce::uint32 argb) noexcept { return juce::Colour (argb); }

inline void applyBaseLookAndFeel (juce::LookAndFeel& lookAndFeel)
{
    lookAndFeel.setColour (juce::ResizableWindow::backgroundColourId, colour (primaryBackground));
    lookAndFeel.setColour (juce::Slider::thumbColourId, colour (primaryAccent));
    lookAndFeel.setColour (juce::Slider::trackColourId, colour (borderColour));
    lookAndFeel.setColour (juce::Label::textColourId, colour (primaryText));
    lookAndFeel.setColour (juce::TextButton::buttonColourId, colour (controlBackground));
    lookAndFeel.setColour (juce::TextButton::textColourOnId, colour (primaryText));
}
}
