# DSP Documentation

Buzzy Gain applies a linear gain derived from a dB parameter. The target gain is smoothed over 20 ms using JUCE's multiplicative smoothed value. Bypass transitions through the same smoother to avoid clicks. Input and output peak snapshots are capped for presentation and published atomically.

Buzzy Echo uses a preallocated stereo circular delay with fractional linear interpolation. Feedback is low-pass filtered to keep repeated echoes controlled, with optional cross-channel feedback for ping-pong operation. Delay, feedback, and mix are smoothed; tempo sync derives a quarter-note delay from the host BPM when available. The delay buffer is allocated only during preparation and is never resized in `processBlock`.
