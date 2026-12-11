#include "../Source/DynamicsProcessor.h"
#include <iostream>
#include <cmath>
int main(){juce::ScopedJuceInitialiser_GUI init;BuzzyDynamicsAudioProcessor p;p.prepareToPlay(48000,128);juce::AudioBuffer<float>b(2,128);b.clear();b.setSample(0,0,1);juce::MidiBuffer m;p.processBlock(b,m);for(int i=0;i<128;++i)if(!std::isfinite(b.getSample(0,i)))return 1;std::cout<<"Buzzy Dynamics tests passed.\n";return 0;}
