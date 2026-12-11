# Architecture

`BuzzyCore` is an interface library exposing shared UI tokens and native JUCE components. Each product owns its processor and editor while consuming those shared components.

`BuzzyGainAudioProcessor` owns the APVTS parameter tree, smoothed gain, and atomic meter snapshots. `BuzzyGainAudioProcessorEditor` owns attachments and a timer-driven presentation layer. The audio callback never invokes graphics code.

`buzzy::dsp::StereoDelay` owns preallocated stereo circular buffers and feedback filter state. Buzzy Echo smooths parameter changes at block boundaries, supports mono/stereo layouts, and keeps delay tails alive while bypassed by removing only the wet contribution.
