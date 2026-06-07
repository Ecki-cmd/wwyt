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
class WWYTAudioProcessorEditor : public juce::AudioProcessorEditor,
    public juce::Slider::Listener,
    private juce::Timer
{
public:
    WWYTAudioProcessorEditor (WWYTAudioProcessor&, juce::AudioProcessorValueTreeState&);
    ~WWYTAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    //Custom

    std::vector<float> OnsetData;
    void timerCallback() override;
    void drawFrame(juce::Graphics&);

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    WWYTAudioProcessor& audioProcessor;
    juce::AudioProcessorValueTreeState& valueTreeState;

    void sliderValueChanged(juce::Slider* slider) override;
    void updateToggleStateBypass();
    void updateToggleStateSpectral();


    //GUI variables
    juce::Slider  Impact;
    juce::Slider  Sensitivity;
    juce::Slider  minf;
    juce::Slider  maxf;
    juce::Slider  tweaker;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> maxfAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> minfAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sensAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tweakAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> impactAttachment;



    juce::TextButton bypass{ "bypass" };
    juce::TextButton useSprectal{ "Spectral Split" };

    juce::Label  ImpactLabel;
    juce::Label  SensitivityLabel;
    juce::Label  minfLabel;
    juce::Label  maxfLabel;
    juce::Label  tweakerLabel;

    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WWYTAudioProcessorEditor)
};
