/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
NewProjectAudioProcessor::NewProjectAudioProcessor()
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
    FifoManager fifo();
}

NewProjectAudioProcessor::~NewProjectAudioProcessor()
{
}

//==============================================================================
const juce::String NewProjectAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool NewProjectAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool NewProjectAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool NewProjectAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double NewProjectAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int NewProjectAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int NewProjectAudioProcessor::getCurrentProgram()
{
    return 0;
}

void NewProjectAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String NewProjectAudioProcessor::getProgramName (int index)
{
    return {};
}

void NewProjectAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void NewProjectAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    params.fs = sampleRate;
    params.numSamples = samplesPerBlock;

    params.numChannels = getMainBusNumInputChannels();

    params.numSamplesBuffer = samplesPerBlock * params.numChannelBuffer;
    params.fftSize = juce::nextPowerOfTwo(params.numSamplesBuffer + 1);
    params.OneSidedFFTBlockSize = params.fftSize / 2 + 1;
    params.blocksize = params.OneSidedFFTBlockSize; // changes when user decides to do funny stuff in daw?
    params.Bandpass.resize(params.OneSidedFFTBlockSize);
    params.odf_stream.resize(200);


    InitParams();

   

    int samples_mismatch = fifo.init(params.numSamples, params.blocksize_plugin, params.numChannels);
    setLatencySamples(samples_mismatch);

}

void NewProjectAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool NewProjectAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void NewProjectAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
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

    
    fifo.in(buffer, params);
    while (fifo.fifo_in.isStillFull(0))
    {
        fifo.readOne(params);

        //HPSS Processing
        HPSS::HPSS_dummy_func(params);
        
        fifo.writeOne(params);
    }
    fifo.out(buffer, params);

}



//==============================================================================
bool NewProjectAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* NewProjectAudioProcessor::createEditor()
{
    return new NewProjectAudioProcessorEditor (*this);
}

//==============================================================================
void NewProjectAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void NewProjectAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NewProjectAudioProcessor();
}

void NewProjectAudioProcessor::InitParams()
{
        //FIFO and general stuff
        params.blocksize_plugin = 421; // Todo: init
        params.channelVector2D.resize(params.numChannels, std::vector<float>(params.numSamples));
        params.channelVector2D_OUT.resize(params.numChannels, std::vector<float>(params.blocksize_plugin));


        params.numSamplesBuffer = params.numSamples * params.numChannelBuffer;
        params.fftSize = juce::nextPowerOfTwo(params.numSamplesBuffer + 1);
        params.numBlocks = std::ceil(params.fs * params.timeDelta / params.numSamples);
        params.OneSidedFFTBlockSize = params.fftSize / 2 + 1;
        params.monoBuffer.resize(params.numSamples, 0.0f);
        params.InputBufferBlock.resize(params.numSamplesBuffer, 0.0f);
        params.OLABuffer.resize(params.numChannels * 3, std::vector<float>(params.numSamplesBuffer, 0.0f));
        params.PsyBlocks.resize(params.numChannels, std::vector<float>(params.numSamplesBuffer, 0.0f));
        params.PsyBlocksFFTMagnitude.resize(params.numChannels * params.t0, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.PsyBlocksFFTPhase.resize(params.numChannels * params.t0, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.channelVector.resize(params.numSamples);
        params.FFTMagOut.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.FFTPhaseOut.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.midIndex = params.PsyBlocks.front().size() / 2;
        params.FFTMagBlock.resize(params.numBlocks, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.FFTPhaseBlock.resize(params.numBlocks, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.percussiveMaskBlock.resize(params.numBlocks, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.FFTMagnitude.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.FFTPhase.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.magblocks_h.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.magblocks_p.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.magblocks_t.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.percussiveMask.resize(params.OneSidedFFTBlockSize, 0.0f);
        params.percussiveMask_memory.resize(params.numBlocks, std::vector<float>(params.numSamples, 0.0f));
        params.FFTMagValarray.resize(params.numBlocks, std::valarray<float>(0.0f, params.OneSidedFFTBlockSize));
        params.FFTPhaseValarray.resize(params.numBlocks, std::valarray<float>(0.0f, params.OneSidedFFTBlockSize));
        params.blockout_blend_Mag.resize(params.numChannels, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.blockout_blend_Phase.resize(params.numChannels, std::vector<float>(params.OneSidedFFTBlockSize, 0.0f));
        params.blockout_blend_Mag_full.resize(params.numChannels, std::vector<float>(params.fftSize, 0.0f));
        params.blockout_blend_Phase_full.resize(params.numChannels, std::vector<float>(params.fftSize, 0.0f));
        params.IFFTout.resize(params.numChannels, std::vector<float>(params.numSamplesBuffer, 0.0f));
        params.outputVector.resize(params.numChannels, std::vector<float>(params.numSamplesBuffer, 0.0f));
        params.medianWindowSize = std::ceil(400 / (params.fs / params.OneSidedFFTBlockSize));
        params.midIndex = params.PsyBlocks.front().size() / 2;
        /*  numSamplesBuffer = numSamples * numChannelBuffer;
        fftSize = juce::nextPowerOfTwo(numSamplesBuffer + 1);
        numBlocks = std::ceil(fs * timeDelta / numSamples);
        OneSidedFFTBlockSize = fftSize / 2 + 1;
        monoBuffer.resize(numSamples, 0.0f);
        InputBufferBlock.resize(numSamplesBuffer, 0.0f);
        OLABuffer.resize(numChannels * 3, std::vector<float>(0.0f, numSamplesBuffer));
        PsyBlocks.resize(numChannels, std::vector<float>(0.0f, numSamplesBuffer));
        PsyBlocksFFTMagnitude.resize(numChannels * t0, std::vector<float>(0.0f, OneSidedFFTBlockSize));
        PsyBlocksFFTPhase.resize(numChannels * t0, std::vector<float>(0.0f, OneSidedFFTBlockSize));
        channelVector.resize(numSamples);
        FFTMagOut.resize(OneSidedFFTBlockSize, 0.0f);
        FFTPhaseOut.resize(OneSidedFFTBlockSize, 0.0f);
        midIndex = PsyBlocks.front().size() / 2;
        FFTMagBlock.resize(numBlocks, std::vector<float>(0.0f, OneSidedFFTBlockSize));
        FFTPhaseBlock.resize(numBlocks, std::vector<float>(0.0f, OneSidedFFTBlockSize));
        percussiveMaskBlock.resize(numBlocks, std::vector<float>(0.0f, OneSidedFFTBlockSize));
        FFTMagnitude.resize(OneSidedFFTBlockSize, 0.0f);
        FFTPhase.resize(OneSidedFFTBlockSize, 0.0f);
        magblocks_h.resize(OneSidedFFTBlockSize, 0.0f);
        magblocks_p.resize(OneSidedFFTBlockSize, 0.0f);
        magblocks_t.resize(OneSidedFFTBlockSize, 0.0f);
        percussiveMask.resize(OneSidedFFTBlockSize, 0.0f);
        FFTMagValarray.resize(numBlocks, std::valarray<float>(OneSidedFFTBlockSize, 0.0f ));
        FFTPhaseValarray.resize(numBlocks, std::valarray<float>(OneSidedFFTBlockSize, 0.0f));*/

        params.counter = 1;

}