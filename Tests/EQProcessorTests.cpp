#include "../Source/EQProcessor.h"
#include <cstdlib>
#include <cmath>
#include <iostream>
int main(){juce::ScopedJuceInitialiser_GUI init;BuzzyEQAudioProcessor p;p.prepareToPlay(48000,128);juce::AudioBuffer<float>b(2,128);b.clear();for(int i=0;i<128;++i)b.setSample(0,i,1);p.parameters.getParameter("low")->setValueNotifyingHost(1);juce::MidiBuffer m;p.processBlock(b,m);if(!(b.getMagnitude(0,0,128)>1))return 1;std::cout<<"Buzzy EQ tests passed.\n";return 0;}
