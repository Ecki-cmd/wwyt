/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WigglWhileYouTweakAudioProcessorEditor::WigglWhileYouTweakAudioProcessorEditor (WigglWhileYouTweakAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p) 
        
  
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (800, 220);
    startTimerHz(30);
    // these define the parameters of Impact
    Impact.setSliderStyle(juce::Slider::LinearHorizontal);
    Impact.setRange(0.0, 5.0, 0.01);
    Impact.setValue(1.0);
    Impact.addListener(this);

    // these define the parameters of Sensitivity
    Sensitivity.setSliderStyle(juce::Slider::LinearHorizontal);
    Sensitivity.setRange(-100.0, 100.0, 1.0);
    Sensitivity.setValue(1.0);
    Sensitivity.addListener(this);

    // these define the parameters of minf
    minf.setSliderStyle(juce::Slider::LinearHorizontal);
    minf.setSkewFactor(0.198);
    minf.setRange(20.0, 22000.0, 1.0);
    minf.setTextValueSuffix(" Hz");
    minf.setValue(20.0);
    minf.addListener(this);

    // these define the parameters of maxf
    maxf.setSliderStyle(juce::Slider::LinearHorizontal);
    maxf.setSkewFactor(0.198);
    maxf.setRange(20.0, 22000.0, 1.0);
    maxf.setTextValueSuffix(" Hz");
    maxf.setValue(22000.0);
    maxf.addListener(this);

    // these define the parameters of tweaker
    tweaker.setSliderStyle(juce::Slider::LinearHorizontal);
    tweaker.setRange(-1.0, 1.0, 0.01);
    tweaker.setValue(0.0);
    tweaker.addListener(this);

    //Radio Buttons
    addAndMakeVisible(bypass);
    addAndMakeVisible(useSprectal);
    bypass.setClickingTogglesState(true);
    useSprectal.setClickingTogglesState(true);
    bypass.onClick = [this] { updateToggleState(); };
    bypass.onClick = [this] { updateToggleState(); };
    // this function adds the slider to the editor
    addAndMakeVisible(&Impact);
    ImpactLabel.setText("Impact", juce::dontSendNotification);
    ImpactLabel.attachToComponent(&Impact, true);

    addAndMakeVisible(&Sensitivity);
    SensitivityLabel.setText("Sensitivity", juce::dontSendNotification);
    SensitivityLabel.attachToComponent(&Sensitivity, true);
    
    addAndMakeVisible(&minf);
    minfLabel.setText("min Frequency", juce::dontSendNotification);
    minfLabel.attachToComponent(&minf, true);
    
    addAndMakeVisible(&maxf);
    maxfLabel.setText("max Frequency", juce::dontSendNotification);
    maxfLabel.attachToComponent(&maxf, true);
    
    addAndMakeVisible(&tweaker);
    tweakerLabel.setText("Tweak", juce::dontSendNotification);
    tweakerLabel.attachToComponent(&tweaker, true);

}




WigglWhileYouTweakAudioProcessorEditor::~WigglWhileYouTweakAudioProcessorEditor()
{
}

//==============================================================================
void WigglWhileYouTweakAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("Wiggle While You Tweak", getLocalBounds(), juce::Justification::top, 1);
    drawFrame(g);
}

void WigglWhileYouTweakAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    auto sliderleft = 100;
    auto sliderLength = 200;
    Impact.setBounds(sliderleft, 30, sliderLength, 20);
    Sensitivity.setBounds(sliderleft, 60, sliderLength, 20);
    minf.setBounds(sliderleft, 90, sliderLength, 20);
    maxf.setBounds(sliderleft, 120, sliderLength, 20);
    tweaker.setBounds(sliderleft, 150, sliderLength, 20);

    bypass.setBounds(40, 185, 80, 25);
    useSprectal.setBounds(150, 185, 80, 25);

}

void WigglWhileYouTweakAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{

    audioProcessor.impact = Impact.getValue();
    audioProcessor.sensitivity = Sensitivity.getValue();
    audioProcessor.tweaker = tweaker.getValue();
    audioProcessor.minf = minf.getValue();
    audioProcessor.maxf = maxf.getValue();
    audioProcessor.calcBandpass = true;



}

void WigglWhileYouTweakAudioProcessorEditor::drawFrame(juce::Graphics& g)
{
    auto width = 450;
    auto height = 170;
    auto xoffset = 350;
    auto yoffset = 25;
    g.drawLine({ (float)xoffset,0,(float)xoffset,(float)getLocalBounds().getHeight() });
    g.drawLine({ (float)xoffset,(float)yoffset + (float)height,(float)getLocalBounds().getWidth(),(float)yoffset + (float)height });
    for (int i = 1; i < audioProcessor.numSamples; ++i)
    {
        OnsetData[i] = audioProcessor.data[i] * Impact.getValue();
        g.drawLine({ (float)juce::jmap(i - 1, 0, onsetlength - 1, 0, width)+xoffset,
                              juce::jmap(OnsetData[i - 1], 0.0f, 1.0f, (float)height, 0.0f)+yoffset,
                      (float)juce::jmap(i,     0, onsetlength - 1, 0, width)+xoffset,
                              juce::jmap(OnsetData[i],     0.0f, 1.0f, (float)height, 0.0f)+yoffset });
    }
}

void WigglWhileYouTweakAudioProcessorEditor::timerCallback()
{
    repaint();
}

void WigglWhileYouTweakAudioProcessorEditor::updateToggleState()
{
    audioProcessor.bypass = bypass.getToggleState();
    audioProcessor.spectSplit = useSprectal.getToggleState();
}


