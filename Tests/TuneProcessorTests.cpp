#include "../Source/TuneProcessor.h"
#include <cmath>
#include <iostream>
int main(){juce::ScopedJuceInitialiser_GUI init;BuzzyTuneAudioProcessor p;p.prepareToPlay(48000,32);juce::AudioBuffer<float>b(2,32);for(int c=0;c<2;++c)for(int i=0;i<32;++i)b.setSample(c,i,.25f);juce::MidiBuffer m;p.processBlock(b,m);if(std::abs(b.getSample(0,0)-.25f)>.00001f)return 1;std::cout<<"Buzzy Tune safe-groundwork tests passed.\n";return 0;}
