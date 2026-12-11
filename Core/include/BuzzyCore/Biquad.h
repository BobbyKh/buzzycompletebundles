#pragma once

#include <cmath>

namespace buzzy::dsp
{
class Biquad final
{
public:
    void reset() noexcept { z1[0] = z1[1] = z2[0] = z2[1] = 0.0f; }

    void setPeaking (float sampleRate, float frequency, float gainDb, float q) noexcept
    {
        const auto omega = 2.0f * 3.14159265358979323846f * frequency / sampleRate;
        const auto alpha = std::sin (omega) / (2.0f * q);
        const auto a = std::pow (10.0f, gainDb / 40.0f);
        set (1.0f + alpha * a, -2.0f * std::cos (omega), 1.0f - alpha * a,
             1.0f + alpha / a, -2.0f * std::cos (omega), 1.0f - alpha / a);
    }

    void setLowShelf (float sampleRate, float frequency, float gainDb) noexcept
    {
        const auto omega = 2.0f * 3.14159265358979323846f * frequency / sampleRate;
        const auto sn = std::sin (omega);
        const auto cs = std::cos (omega);
        const auto a = std::pow (10.0f, gainDb / 40.0f);
        const auto beta = 2.0f * std::sqrt (a) * sn * 0.5f;
        set (a * ((a + 1.0f) - (a - 1.0f) * cs + beta), 2.0f * a * ((a - 1.0f) - (a + 1.0f) * cs),
             a * ((a + 1.0f) - (a - 1.0f) * cs - beta), (a + 1.0f) + (a - 1.0f) * cs + beta,
             -2.0f * ((a - 1.0f) + (a + 1.0f) * cs), (a + 1.0f) + (a - 1.0f) * cs - beta);
    }

    void setHighShelf (float sampleRate, float frequency, float gainDb) noexcept
    {
        const auto omega = 2.0f * 3.14159265358979323846f * frequency / sampleRate;
        const auto sn = std::sin (omega);
        const auto cs = std::cos (omega);
        const auto a = std::pow (10.0f, gainDb / 40.0f);
        const auto beta = 2.0f * std::sqrt (a) * sn * 0.5f;
        set (a * ((a + 1.0f) + (a - 1.0f) * cs + beta), -2.0f * a * ((a - 1.0f) + (a + 1.0f) * cs),
             a * ((a + 1.0f) + (a - 1.0f) * cs - beta), (a + 1.0f) - (a - 1.0f) * cs + beta,
              2.0f * ((a - 1.0f) - (a + 1.0f) * cs), (a + 1.0f) - (a - 1.0f) * cs - beta);
    }

    void setLowPass (float sampleRate, float frequency, float q = 0.7071f) noexcept
    {
        const auto omega = 2.0f * 3.14159265358979323846f * frequency / sampleRate;
        const auto sn = std::sin (omega);
        const auto cs = std::cos (omega);
        const auto alpha = sn / (2.0f * q);
        set ( (1.0f - cs) * 0.5f, 1.0f - cs, (1.0f - cs) * 0.5f,
              1.0f + alpha, -2.0f * cs, 1.0f - alpha);
    }

    void setHighPass (float sampleRate, float frequency, float q = 0.7071f) noexcept
    {
        const auto omega = 2.0f * 3.14159265358979323846f * frequency / sampleRate;
        const auto sn = std::sin (omega);
        const auto cs = std::cos (omega);
        const auto alpha = sn / (2.0f * q);
        set ( (1.0f + cs) * 0.5f, -(1.0f + cs), (1.0f + cs) * 0.5f,
              1.0f + alpha, -2.0f * cs, 1.0f - alpha);
    }

    float process (float input, int channel) noexcept
    {
        const auto output = b0 * input + z1[channel];
        z1[channel] = b1 * input - a1 * output + z2[channel];
        z2[channel] = b2 * input - a2 * output;
        return output;
    }

private:
    void set (float aa0, float aa1, float aa2, float bb0, float bb1, float bb2) noexcept
    {
        b0 = aa0 / bb0; b1 = aa1 / bb0; b2 = aa2 / bb0;
        a1 = bb1 / bb0; a2 = bb2 / bb0;
    }
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1[2] {}, z2[2] {};
};
}
