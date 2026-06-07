/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <string>


//==============================================================================
WWYTAudioProcessorEditor::WWYTAudioProcessorEditor(WWYTAudioProcessor& p, juce::AudioProcessorValueTreeState& vts)
    : AudioProcessorEditor (&p), audioProcessor (p), valueTreeState(vts)
{
    // Make sure that before the constructor has finished, you've set the
        // editor's size to whatever you need it to be.
    setSize(800, 220);
    startTimerHz(24);
    // these define the parameters of Impact
    Impact.setSliderStyle(juce::Slider::LinearHorizontal);
    impactAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(valueTreeState, "impact", Impact));
    Impact.setValue(p.params.impact);
    Impact.addListener(this);

    // these define the parameters of Sensitivity
    Sensitivity.setSliderStyle(juce::Slider::LinearHorizontal);
    sensAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(valueTreeState, "sens", Sensitivity));
    Sensitivity.setValue(p.params.sensitivity);
    Sensitivity.addListener(this);

    // these define the parameters of minf
    minf.setSliderStyle(juce::Slider::LinearHorizontal);
    minfAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(valueTreeState, "minf", minf));
    minf.setTextValueSuffix(" Hz");
    minf.setValue(p.params.minf);
    minf.addListener(this);

    // these define the parameters of maxf
    maxf.setSliderStyle(juce::Slider::LinearHorizontal);
    maxfAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(valueTreeState, "maxf", maxf)); 
    maxf.setTextValueSuffix(" Hz");
    maxf.addListener(this);

    // these define the parameters of tweaker
    tweaker.setSliderStyle(juce::Slider::LinearHorizontal);
    tweakAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(valueTreeState, "tweak", tweaker));
    tweaker.setValue(p.params.tweaker);
    tweaker.addListener(this);

    //Radio Buttons
    addAndMakeVisible(bypass);
    addAndMakeVisible(useSprectal);
    bypass.setClickingTogglesState(true);
    useSprectal.setClickingTogglesState(true);
    bypass.onClick = [this] { updateToggleStateBypass(); };
    useSprectal.onClick = [this] { updateToggleStateSpectral(); };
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

WWYTAudioProcessorEditor::~WWYTAudioProcessorEditor()
{
}

//==============================================================================
void WWYTAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::white);
    g.setFont(15.0f);
    g.drawFittedText("Wiggle While You Tweak", getLocalBounds(), juce::Justification::top, 1);
    drawFrame(g);
}

void WWYTAudioProcessorEditor::resized()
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


void WWYTAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{

    audioProcessor.params.impact = Impact.getValue();
    audioProcessor.params.sensitivity = Sensitivity.getValue();
    audioProcessor.params.tweaker = tweaker.getValue();
    audioProcessor.params.minf = minf.getValue();
    audioProcessor.params.maxf = maxf.getValue();
    audioProcessor.params.calcBandpass = true;




}

void WWYTAudioProcessorEditor::drawFrame(juce::Graphics& g)
{
    auto width = 450;
    auto height = 170;
    auto xoffset = 350;
    auto yoffset = 25;
    OnsetData.resize(audioProcessor.params.odf_stream.size());
    if (audioProcessor.params.redflag) {
        g.setColour(juce::Colours::crimson);
    }
    else
    {
        g.setColour(juce::Colours::beige);
    }
    g.drawLine({ (float)xoffset,0,(float)xoffset,(float)getLocalBounds().getHeight() });
    g.drawLine({ (float)xoffset,(float)yoffset + (float)height,(float)getLocalBounds().getWidth(),(float)yoffset + (float)height });
    for (int i = 1; i < audioProcessor.params.odf_stream.size(); i++)
    {
        OnsetData[i] = audioProcessor.params.odf_stream[i] * Impact.getValue();
        if (OnsetData[i] != OnsetData[i]) {OnsetData[i] = 0.0f;}
        g.drawLine({ (float)juce::jmap(i - 1, 0, (int)audioProcessor.params.odf_stream.size() - 1, 0, width) + xoffset,
                              juce::jmap(OnsetData[i - 1], 0.0f, 1.0f, (float)height, 0.0f) + yoffset,
                      (float)juce::jmap(i,     0, (int)audioProcessor.params.odf_stream.size() - 1, 0, width) + xoffset,
                              juce::jmap(OnsetData[i], 0.0f, 1.0f, (float)height, 0.0f) + yoffset });
    }
    audioProcessor.params.redflag = false;
}

void WWYTAudioProcessorEditor::timerCallback()
{
    repaint();
}

void WWYTAudioProcessorEditor::updateToggleStateBypass()
{
    audioProcessor.params.bypass = bypass.getToggleState();
    if (audioProcessor.params.bypass)
    {
        bypass.setColour(juce::TextButton::buttonOnColourId, juce::Colours::darkseagreen);
    }
}
void WWYTAudioProcessorEditor::updateToggleStateSpectral()
{
    audioProcessor.params.spectSplit = useSprectal.getToggleState();
    if (audioProcessor.params.spectSplit)
    {
        useSprectal.setColour(juce::TextButton::buttonOnColourId, juce::Colours::darkseagreen);
    }
}