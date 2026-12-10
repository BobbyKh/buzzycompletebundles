# Architecture

`BuzzyCore` is an interface library exposing shared UI tokens and native JUCE components. Each product owns its processor and editor while consuming those shared components.

`BuzzyGainAudioProcessor` owns the APVTS parameter tree, smoothed gain, and atomic meter snapshots. `BuzzyGainAudioProcessorEditor` owns attachments and a timer-driven presentation layer. The audio callback never invokes graphics code.
