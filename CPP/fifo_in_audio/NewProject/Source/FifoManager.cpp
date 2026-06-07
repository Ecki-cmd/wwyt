/*
  ==============================================================================

    FifoMangercpp.cpp
    Created: 10 Apr 2024 2:03:35pm
    Author:  woege

  ==============================================================================
*/


#include "FifoManager.h"

// Constructor
FifoManager::FifoManager() {
}


//use this also to write setLatency of plugin in prepare2play
int FifoManager::init(int numSamplesDAW, int numSamplesPlugin, int numChannels)
{
    //FifoBuffer fifo_in();
    //FifoBuffer fifo_out();

    fifo_in.adaptSettings(numSamplesDAW, numSamplesPlugin, numChannels);
    fifo_out.adaptSettings(numSamplesPlugin, numSamplesDAW, numChannels);

    fifo_in.calcSampleMismatch();
    int sample_mismatch = fifo_in.getLatency();
    fifo_out.setSampleMismatch(sample_mismatch);

    return sample_mismatch;
    
}

// Method to push samples into FIFO
void FifoManager::in(juce::AudioBuffer<float>& InputBuffer, HPSSParam& p)
{
    p.numChannels = InputBuffer.getNumChannels();
    p.numSamples = InputBuffer.getNumSamples();
    /*
    if (fifo_out.blocksizeHasChanged(p.blocksize_plugin, p.numSamples) || fifo_out.numChannelsHasChanged(p.numChannels))
    {
        fifo_in.adaptSettings(p.numSamples, p.blocksize_plugin, p.numChannels);
        fifo_out.adaptSettings(p.blocksize_plugin, p.numSamples, p.numChannels);
        fifo_in.mute();
        fifo_out.mute();
    }
    */
    for (int channel = 0; channel < p.numChannels; channel++)
    {
        const float* channelData = InputBuffer.getReadPointer(channel);
        float t = channelData[1];
        fifo_in.write(channelData, true, channel);
    }
}

void FifoManager::readOne(HPSSParam& p)
{
    for (int channel = 0; channel < p.numChannels; channel++)
    {
        std::vector<float> tmp = fifo_in.read(channel);
        p.channelVector2D[channel] = tmp;
    }
}
void FifoManager::writeOne(HPSSParam& p)
{
    for (int channel = 0; channel < p.numChannels; channel++)
    {
        std::vector<float> tmp = p.channelVector2D_OUT[channel];
        fifo_out.write(tmp, false, channel);
    }
}




// Method to retrieve samples from FIFO
void FifoManager::out(juce::AudioBuffer<float>& InputBuffer, HPSSParam& p)
{
    for (int i = 0; i < p.numChannels; i++)
    {
        while (fifo_out.isStillFull(i) == true)
        {
            float* channelData = InputBuffer.getWritePointer(i);
            std::vector<float>  tmp_vec = fifo_out.read(i);
            for (int sample = 0; sample < InputBuffer.getNumSamples(); sample++)
            {
                channelData[sample] = tmp_vec[sample];
            }
        }
    }
}
