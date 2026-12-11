#include "EQProcessor.h"
#include "EQEditor.h"
#include <vector>
#include <cmath>
namespace { constexpr auto lowId="low", midId="mid", highId="high", bypassId="bypass"; }
BuzzyEQAudioProcessor::BuzzyEQAudioProcessor() : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true).withOutput ("Output", juce::AudioChannelSet::stereo(), true)), parameters (*this, nullptr, "PARAMETERS", createParameterLayout()) {}
juce::AudioProcessorValueTreeState::ParameterLayout BuzzyEQAudioProcessor::createParameterLayout()
{ std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
  for (auto item : { std::pair { lowId, "Low" }, std::pair { midId, "Mid" }, std::pair { highId, "High" } }) p.push_back (std::make_unique<juce::AudioParameterFloat> (item.first, item.second, juce::NormalisableRange<float> (-18, 18, .01f), 0, juce::AudioParameterFloatAttributes().withLabel ("dB")));
  p.push_back (std::make_unique<juce::AudioParameterBool> (bypassId, "Bypass", false)); return { p.begin(), p.end() }; }
void BuzzyEQAudioProcessor::prepareToPlay (double sr, int) { sampleRate = static_cast<float> (sr); low.reset(); mid.reset(); high.reset(); inputLevel=0; outputLevel=0; }
bool BuzzyEQAudioProcessor::isBusesLayoutSupported (const BusesLayout& l) const { const auto& i=l.getChannelSet(true,0); return (i==juce::AudioChannelSet::mono()||i==juce::AudioChannelSet::stereo())&&i==l.getChannelSet(false,0); }
void BuzzyEQAudioProcessor::processBlock (juce::AudioBuffer<float>& b, juce::MidiBuffer&) { juce::ScopedNoDenormals n; const bool bypass=parameters.getRawParameterValue(bypassId)->load()>.5f; low.setLowShelf(sampleRate,100, bypass?0:parameters.getRawParameterValue(lowId)->load()); mid.setPeaking(sampleRate,1000,bypass?0:parameters.getRawParameterValue(midId)->load(),.8f); high.setHighShelf(sampleRate,8000,bypass?0:parameters.getRawParameterValue(highId)->load()); float in=0,out=0; for(int s=0;s<b.getNumSamples();++s) for(int c=0;c<b.getNumChannels();++c){ auto x=b.getSample(c,s); in=juce::jmax(in,std::abs(x)); x=low.process(x,c); x=mid.process(x,c); x=high.process(x,c); b.setSample(c,s,x); out=juce::jmax(out,std::abs(x)); } inputLevel.store(juce::jmin(in,1.f)); outputLevel.store(juce::jmin(out,1.f)); }
juce::AudioProcessorEditor* BuzzyEQAudioProcessor::createEditor(){return new BuzzyEQAudioProcessorEditor(*this);}
void BuzzyEQAudioProcessor::getStateInformation(juce::MemoryBlock& d){if(auto x=parameters.copyState().createXml())copyXmlToBinary(*x,d);}
void BuzzyEQAudioProcessor::setStateInformation(const void* d,int s){if(auto x=getXmlFromBinary(d,s))if(x->hasTagName(parameters.state.getType()))parameters.replaceState(juce::ValueTree::fromXml(*x));}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new BuzzyEQAudioProcessor();}
