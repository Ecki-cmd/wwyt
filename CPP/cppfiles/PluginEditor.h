/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "vector"

//==============================================================================
/**
*/
class WigglWhileYouTweakAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                                public juce::Slider::Listener,
                                                private juce::Timer
{
public:
    WigglWhileYouTweakAudioProcessorEditor (WigglWhileYouTweakAudioProcessor&);
    ~WigglWhileYouTweakAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    float OnsetData[512];
    void timerCallback() override;
    void drawFrame(juce::Graphics&);
private:

    void sliderValueChanged(juce::Slider* slider) override;
    void updateToggleState();
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    WigglWhileYouTweakAudioProcessor& audioProcessor;

    juce::Slider  Impact;
    juce::Slider  Sensitivity;
    juce::Slider  minf;
    juce::Slider  maxf;
    juce::Slider  tweaker;

    juce::TextButton bypass{ "bypass" };
    juce::TextButton useSprectal{ "Spectral Split" };

    juce::Label  ImpactLabel;
    juce::Label  SensitivityLabel;
    juce::Label  minfLabel;
    juce::Label  maxfLabel;
    juce::Label  tweakerLabel;

    int onsetlength = 512;
    float data[512];

    
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WigglWhileYouTweakAudioProcessorEditor)
};


