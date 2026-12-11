#include "../Source/CompleteProcessor.h"
#include <iostream>
#include <cmath>
int main(){juce::ScopedJuceInitialiser_GUI init;BuzzyCompleteAudioProcessor p;p.prepareToPlay(48000,128);juce::AudioBuffer<float>b(2,128);b.clear();b.setSample(0,0,1);juce::MidiBuffer m;p.processBlock(b,m);for(int c=0;c<2;++c)for(int i=0;i<128;++i)if(!std::isfinite(b.getSample(c,i)))return 1;std::cout<<"Buzzy Complete tests passed.\n";return 0;}
