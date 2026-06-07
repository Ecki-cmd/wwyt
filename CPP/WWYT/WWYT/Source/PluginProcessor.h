/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <valarray>
#include "Params.h"
#include "FifoManager.h"


//==============================================================================
/**
*/
class WWYTAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    WWYTAudioProcessor();
    ~WWYTAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;


    //WWYT Add ons:
    void WWYTAudioProcessor::CalculateBandbass();
    void WWYTAudioProcessor::InitParams();

    HPSSParam params;
    FifoManager fifo;

    juce::AudioParameterFloat* IMPACT;
    juce::AudioParameterFloat* SENS;
    juce::AudioParameterFloat* TWEAK;
    juce::AudioParameterFloat* MINF;
    juce::AudioParameterFloat* MAXF;

private:
    //==============================================================================
    juce::AudioProcessorValueTreeState myValueTreeState;
   

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WWYTAudioProcessor)
};
