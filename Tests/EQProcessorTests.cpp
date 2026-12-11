#include "../Source/EQProcessor.h"
#include <cstdlib>
#include <cmath>
#include <iostream>
int main(){juce::ScopedJuceInitialiser_GUI init;BuzzyEQAudioProcessor p;p.prepareToPlay(48000,128);juce::AudioBuffer<float>b(2,128);b.clear();for(int i=0;i<128;++i)b.setSample(0,i,1);p.parameters.getParameter("low")->setValueNotifyingHost(1);p.parameters.getParameter("low_mid")->setValueNotifyingHost(-1);juce::MidiBuffer m;p.processBlock(b,m);if(!(b.getMagnitude(0,0,128)>1))return 1;p.parameters.getParameter("bypass")->setValueNotifyingHost(1);p.parameters.getParameter("input_gain")->setValueNotifyingHost(1);p.parameters.getParameter("output_gain")->setValueNotifyingHost(0);for(int i=0;i<128;++i){b.setSample(0,i,.25f);b.setSample(1,i,-.125f);}p.processBlock(b,m);for(int i=0;i<128;++i)if(std::abs(b.getSample(0,i)-.25f)>1e-6f||std::abs(b.getSample(1,i)+.125f)>1e-6f)return 1;std::cout<<"Buzzy EQ tests passed.\n";return 0;}
