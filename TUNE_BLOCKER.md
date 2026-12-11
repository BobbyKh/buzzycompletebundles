# Buzzy Tune Blocker

Buzzy Tune is shipped as a safe groundwork target, not as a pitch-correction product. Its APVTS parameters, native editor, state serialization, mono/stereo layout validation, and bypass-safe passthrough are verified. `processBlock` intentionally does not modify audio.

A production pitch-correction implementation still requires a tested monophonic pitch detector, voiced/unvoiced handling, octave/error rejection, target-note quantization, phase-coherent resampling or a suitable low-latency algorithm, latency reporting, and artifact/performance validation. No such implementation is present in this repository, so claiming correction would be unsafe and misleading.
