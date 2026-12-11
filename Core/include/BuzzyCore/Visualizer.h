#pragma once

#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <cmath>

namespace buzzy::ui
{
class VisualizerState final
{
public:
    static constexpr int waveformSize = 192;
    static constexpr int spectrumSize = 24;

    void push (const juce::AudioBuffer<float>& buffer) noexcept
    {
        const auto channels = juce::jmin (2, buffer.getNumChannels());
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            auto sample = channels > 0 ? buffer.getSample (0, i) : 0.0f;
            if (channels > 1)
                sample = 0.5f * (sample + buffer.getSample (1, i));
            waveform[waveWrite].store (sample, std::memory_order_relaxed);
            waveWrite = (waveWrite + 1) % waveformSize;
            fftInput[fftWrite++] = sample;
            if (fftWrite == fftSize)
            {
                for (int n = 0; n < fftSize; ++n)
                    fftData[static_cast<size_t> (n)] = fftInput[static_cast<size_t> (n)] * (0.5f - 0.5f * std::cos (2.0f * juce::MathConstants<float>::pi * n / (fftSize - 1)));
                fft.performRealOnlyForwardTransform (fftData.data());
                for (int band = 0; band < spectrumSize; ++band)
                {
                    const auto first = static_cast<int> (std::pow (fftSize * 0.5f, static_cast<float> (band) / spectrumSize));
                    const auto last = juce::jmax (first + 1, static_cast<int> (std::pow (fftSize * 0.5f, static_cast<float> (band + 1) / spectrumSize)));
                    float peak = 0.0f;
                    for (int bin = first; bin < last && bin < fftSize / 2; ++bin)
                        peak = juce::jmax (peak, std::abs (fftData[static_cast<size_t> (bin)]));
                    spectrum[static_cast<size_t> (band)].store (juce::jlimit (0.0f, 1.0f, peak * 0.02f), std::memory_order_relaxed);
                }
                fftWrite = 0;
            }
        }
    }

    float waveformAt (int index) const noexcept { return waveform[static_cast<size_t> (index % waveformSize)].load (std::memory_order_relaxed); }
    float spectrumAt (int index) const noexcept { return spectrum[static_cast<size_t> (index % spectrumSize)].load (std::memory_order_relaxed); }

private:
    static constexpr int fftOrder = 10;
    static constexpr int fftSize = 1 << fftOrder;
    juce::dsp::FFT fft { fftOrder };
    std::array<float, fftSize * 2> fftData {};
    std::array<float, fftSize> fftInput {};
    std::array<std::atomic<float>, waveformSize> waveform {};
    std::array<std::atomic<float>, spectrumSize> spectrum {};
    int waveWrite = 0;
    int fftWrite = 0;
};

inline VisualizerState sharedVisualizer;

class Visualizer final : public juce::Component
{
public:
    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff111318));
        g.fillRoundedRectangle (area, 6.0f);
        g.setColour (juce::Colour (0xff30343d));
        g.drawHorizontalLine (getHeight() / 2, 8.0f, static_cast<float> (getWidth() - 8));
        juce::Path wave;
        for (int i = 0; i < VisualizerState::waveformSize; ++i)
        {
            const auto x = 8.0f + static_cast<float> (i) / (VisualizerState::waveformSize - 1) * static_cast<float> (getWidth() - 16);
            const auto y = area.getCentreY() - juce::jlimit (-1.0f, 1.0f, sharedVisualizer.waveformAt (i)) * area.getHeight() * 0.38f;
            if (i == 0) wave.startNewSubPath (x, y); else wave.lineTo (x, y);
        }
        g.setColour (juce::Colour (0xffffc400));
        g.strokePath (wave, juce::PathStrokeType (1.2f));
        const auto barWidth = (getWidth() - 16.0f) / VisualizerState::spectrumSize;
        for (int i = 0; i < VisualizerState::spectrumSize; ++i)
        {
            const auto height = sharedVisualizer.spectrumAt (i) * (area.getHeight() * 0.45f);
            g.setColour (juce::Colour (0xffffc400).withAlpha (0.55f));
            g.fillRect (8.0f + i * barWidth, area.getBottom() - height - 5.0f, juce::jmax (1.0f, barWidth - 1.0f), height);
        }
    }
};
}
