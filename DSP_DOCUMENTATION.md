# DSP Documentation

Buzzy Gain applies a linear gain derived from a dB parameter. The target gain is smoothed over 20 ms using JUCE's multiplicative smoothed value. Bypass transitions through the same smoother to avoid clicks. Input and output peak snapshots are capped for presentation and published atomically.
