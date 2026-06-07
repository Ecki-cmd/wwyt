/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/


#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "hpss_test_center2.cpp"
#include "psycho.h"
#include <chrono>
#include <iostream>


//==============================================================================
WWYTAudioProcessor::WWYTAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),

#endif
     myValueTreeState(*this, nullptr, juce::Identifier("myParameters"),
        {
           std::make_unique<juce::AudioParameterFloat>("maxf", "Maxf", juce::NormalisableRange<float>(20.0f,22000.0f,1.0f,0.198f),22000.0f),
           std::make_unique<juce::AudioParameterFloat>("minf", "Minf",  juce::NormalisableRange<float>(20.0f,22000.0f,1.0f,0.198f),20.0f),
           std::make_unique<juce::AudioParameterFloat>("tweak", "Tweak", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f),0.0f),
           std::make_unique<juce::AudioParameterFloat>("sens", "Sens", juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f),1.0f),
           std::make_unique<juce::AudioParameterFloat>("impact", "Impact", juce::NormalisableRange<float>(0.0f, 5.0f, 0.01f),1.0f)

        })

{
    MAXF = dynamic_cast<juce::AudioParameterFloat*>(myValueTreeState.getParameter("maxf"));
    MINF = dynamic_cast<juce::AudioParameterFloat*>(myValueTreeState.getParameter("minf"));
    TWEAK = dynamic_cast<juce::AudioParameterFloat*>(myValueTreeState.getParameter("tweak"));
    SENS = dynamic_cast<juce::AudioParameterFloat*>(myValueTreeState.getParameter("sens"));
    IMPACT = dynamic_cast<juce::AudioParameterFloat*>(myValueTreeState.getParameter("impact"));
    FifoManager fifo();
}

WWYTAudioProcessor::~WWYTAudioProcessor()
{
}

//==============================================================================
const juce::String WWYTAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool WWYTAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool WWYTAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool WWYTAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double WWYTAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int WWYTAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int WWYTAudioProcessor::getCurrentProgram()
{
    return 0;
}

void WWYTAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String WWYTAudioProcessor::getProgramName (int index)
{
    return {};
}

void WWYTAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void WWYTAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    params.fs = sampleRate;
    params.numSamples = samplesPerBlock;
    params.numChannels = getMainBusNumInputChannels();
    
    // Init all parameters
    InitParams();

    //Psychomatrix calculate only once:
    const float ps_length = 50;
    const float time_ratio = 0.5;
    const float frequ_ratio = 0.5;
    params.psymat = PSY::psychomat(params.t0,params.f0, time_ratio, frequ_ratio, ps_length, params.fftSize, params.fs);

    int samples_mismatch = fifo.init(params.numSamples, params.blocksize_plugin, params.numChannels);

    setLatencySamples(params.t0* samplesPerBlock + samples_mismatch);
    //setLatencySamples(0);
}

void WWYTAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool WWYTAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void WWYTAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // If slider has changed, re-Clac Bandpass
    if (params.calcBandpass)
    {
        CalculateBandbass();
    }

    fifo.in(buffer, params);
    while(fifo.fifo_in.isStillFull(0))
    {
        fifo.readOne(params);
        
        HPSS::HPSS(params);
        
        fifo.writeOne(params);

    }
    fifo.out(buffer, params);
    
    //This was in the default:
    //// This is the place where you'd normally do the guts of your plugin's
    //// audio processing...
    //// Make sure to reset the state if your inner loop is processing
    //// the samples and the outer loop is handling the channels.
    //// Alternatively, you can process the samples with the channels
    //// interleaved by keeping the same state.
    //for (int channel = 0; channel < totalNumInputChannels; ++channel)
    //{
    //    auto* channelData = buffer.getWritePointer (channel);

    //    // ..do something to the data...
    //}
}

//==============================================================================
bool WWYTAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* WWYTAudioProcessor::createEditor()
{
    return new WWYTAudioProcessorEditor (*this,myValueTreeState);
}

//==============================================================================
void WWYTAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = myValueTreeState.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void WWYTAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(myValueTreeState.state.getType()))
            myValueTreeState.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WWYTAudioProcessor();
}

// Function to re calc is Slider values have changed
void WWYTAudioProcessor::CalculateBandbass()
{
    int maxf_inBins;
    int minf_inBins;
    int bandpass_order = 5;

    maxf_inBins = ceil(params.maxf / (22000.0f / params.blocksize)); // linear to bin convertion
    minf_inBins = ceil(params.minf / (22000.0f / params.blocksize)); // linear to bin convertion

    for (float i = 1; i <= params.blocksize; ++i)
    {
        params.Bandpass[(int)i - 1] = sqrt(1 / (1 + pow((i / maxf_inBins), (2.0 * bandpass_order)))); // Lowpass
        params.Bandpass[(int)i - 1] = params.Bandpass[(int)i - 1] * sqrt(1 / (1 + pow((minf_inBins / i), (2.0 * bandpass_order)))); // Highpass * lowpass = Bandpass
    }
    params.calcBandpass = false;
}

void WWYTAudioProcessor::InitParams()
{
    // HPSS Function
    params.bypass = false;
    params.threshold = 0.5;
    params.odf_mean = 1.0f;
    params.odf = 0.0f;
    params.odf_new = 0.0f;
    params.t0 = 1;
    params.f0 = 1;
    params.sensitivity = *SENS;
    params.tweaker = *TWEAK;
    params.impact = *IMPACT;
    params.minf = *MINF;
    params.maxf = *MAXF;
    params.odf_stream.resize(200);
    params.blocksize_plugin = juce::nextPowerOfTwo(params.numSamples);
    params.channelVector2D.resize(params.numChannels, std::vector<float>(params.blocksize_plugin,0.0f));
    params.channelVector2D_OUT.resize(params.numChannels, std::vector<float>(params.blocksize_plugin, 0.0f));
    params.numSamplesBuffer = params.blocksize_plugin * params.numChannelBuffer;
    params.fftSize = juce::nextPowerOfTwo(params.blocksize_plugin + 1);
    params.numBlocks = std::ceil(params.fs * params.timeDelta / params.blocksize_plugin);
    params.OneSidedFFTBlockSize = params.fftSize / 2 + 1;
    params.Bandpass.resize(params.OneSidedFFTBlockSize);
    params.blocksize = params.OneSidedFFTBlockSize; // changes when user decides to do funny stuff in daw?
    params.monoBuffer.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.InputBufferBlock.resize(params.numSamplesBuffer, 0.0f);
    params.OLABuffer.resize(params.numChannels * 2, std::vector<float>(params.numSamplesBuffer,0.0f));
    params.PsyBlocks.resize(params.numChannels, std::vector<float>(params.numSamplesBuffer, 0.0f));
    params.PsyBlocksFFTMagnitude.resize(params.numChannels * params.t0, std::vector<float>( params.OneSidedFFTBlockSize,0.0f));
    params.PsyBlocksFFTPhase.resize(params.numChannels * params.t0, std::vector<float>( params.OneSidedFFTBlockSize,0.0f));
    params.channelVector.resize(params.blocksize_plugin);
    params.FFTMagOut.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.FFTPhaseOut.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.midIndex = params.PsyBlocks.front().size() / 2;
    params.FFTMagBlock.resize(params.numBlocks, std::vector<float>( params.OneSidedFFTBlockSize,0.0f));
    params.FFTPhaseBlock.resize(params.numBlocks, std::vector<float>(params.OneSidedFFTBlockSize,0.0f));
    params.percussiveMaskBlock.resize(params.numBlocks, std::vector<float>(params.OneSidedFFTBlockSize,0.0f));
    params.FFTMagnitude.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.FFTPhase.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.magblocks_h.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.magblocks_p.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.magblocks_t.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.percussiveMask.resize(params.OneSidedFFTBlockSize, 0.0f);
    params.percussiveMask_memory.resize(params.numBlocks, std::vector<float>(params.blocksize_plugin, 0.0f));
    params.FFTMagValarray.resize(params.numBlocks, std::valarray<float>(0.0f,params.OneSidedFFTBlockSize));
    params.FFTPhaseValarray.resize(params.numBlocks, std::valarray<float>(0.0f,params.OneSidedFFTBlockSize));
    params.blockout_blend_Mag.resize(params.numChannels, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
    params.blockout_blend_Phase.resize(params.numChannels, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
    params.blockout_blend_Mag_full.resize(params.numChannels, std::vector<float>(params.fftSize, 0.0f));
    params.blockout_blend_Phase_full.resize(params.numChannels, std::vector<float>(params.fftSize, 0.0f));
    params.IFFTout.resize(params.numChannels, std::vector<float>(params.numSamplesBuffer, 0.0f));
    params.outputVector.resize(params.numChannels, std::vector<float>(params.blocksize_plugin, 0.0f));
    params.medianWindowSize = std::ceil(400 / (params.fs /params.OneSidedFFTBlockSize));
    params.midIndex = params.PsyBlocks.front().size() / 2;
    params.counter = 1;
}


