/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WigglWhileYouTweakAudioProcessor::WigglWhileYouTweakAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

WigglWhileYouTweakAudioProcessor::~WigglWhileYouTweakAudioProcessor()
{
}

//==============================================================================
const juce::String WigglWhileYouTweakAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool WigglWhileYouTweakAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool WigglWhileYouTweakAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool WigglWhileYouTweakAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double WigglWhileYouTweakAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int WigglWhileYouTweakAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int WigglWhileYouTweakAudioProcessor::getCurrentProgram()
{
    return 0;
}

void WigglWhileYouTweakAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String WigglWhileYouTweakAudioProcessor::getProgramName (int index)
{
    return {};
}

void WigglWhileYouTweakAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void WigglWhileYouTweakAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..

    setLatencySamples(fft[0].getLatencyInSamples());

    fft[0].reset();
    fft[1].reset();
}

void WigglWhileYouTweakAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool WigglWhileYouTweakAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  //#if JucePlugin_IsMidiEffect
  //  juce::ignoreUnused (layouts);
  //  return true;
  //#else
  //  // This is the place where you check if the layout is supported.
  //  // In this template code we only support mono or stereo.
  //  // Some plugin hosts, such as certain GarageBand versions, will only
  //  // load plugins that support stereo bus layouts.
  //  if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
  //   && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
  //      return false;

  //  // This checks if the input layout matches the output layout
  // #if ! JucePlugin_IsSynth
  //  if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
  //      return false;
  // #endif

  //  return true;
  //#endif

    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}
#endif

void WigglWhileYouTweakAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto numInputChannels = getTotalNumInputChannels();
    auto numOutputChannels = getTotalNumOutputChannels();
    auto numSamples = buffer.getNumSamples();

    for (auto i = numInputChannels; i < numOutputChannels; ++i) {
        buffer.clear(i, 0, numSamples);
    }

    bool bypassed = false;

    float* channelL = buffer.getWritePointer(0);
    float* channelR = buffer.getWritePointer(1);

    // Processing on a sample-by-sample basis:
    for (int sample = 0; sample < numSamples; ++sample) {
        float sampleL = channelL[sample];
        float sampleR = channelR[sample];

        sampleL = fft[0].processSample(sampleL, bypassed);
        sampleR = fft[1].processSample(sampleR, bypassed);

        channelL[sample] = sampleL;
        channelR[sample] = sampleR;
    }

    /*
    // Processing the entire block at once:
    for (int channel = 0; channel < numInputChannels; ++channel) {
        auto* channelData = buffer.getWritePointer(channel);
        fft[channel].processBlock(channelData, numSamples, bypassed);
    }
    */
}

//==============================================================================
bool WigglWhileYouTweakAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* WigglWhileYouTweakAudioProcessor::createEditor()
{
    return new WigglWhileYouTweakAudioProcessorEditor (*this);
}

//==============================================================================
void WigglWhileYouTweakAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void WigglWhileYouTweakAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WigglWhileYouTweakAudioProcessor();
}
