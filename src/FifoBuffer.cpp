/*
  ==============================================================================

    FifoBuffer.cpp
    Created: 7 Mar 2024 2:51:27pm
    Author:  woege

  ==============================================================================
*/

#include "FifoBuffer.h"
// FifoBuffer.cpp

FifoBuffer::FifoBuffer() :
    numOutputSamples_(0), numInputSamples_(0),
    idx_output(0), idx_internal_write(0), idx_internal_read(0), len_internal_buffer(0),
    num_blocks_needed(0), sample_mismatch(0), numChannelsDAW(0), muted(false)
{
    output_buffer.resize(numOutputSamples_);
    internal_buffer.resize(0);
}

FifoBuffer::FifoBuffer(int numInputSamples, int numOutputSamples, int numChannels) :
    numOutputSamples_(numOutputSamples), numInputSamples_(numInputSamples), 
    idx_output(0), idx_internal_write(0), idx_internal_read(0), len_internal_buffer(0),
    muted(false), num_blocks_needed(0), sample_mismatch(0),numChannelsDAW(numChannels)
{
    internal_buffer.resize(numChannelsDAW, std::vector<float>(numOutputSamples_));
    output_buffer.resize(numChannelsDAW, std::vector<float>(numOutputSamples_));
    len_internal_buffer.resize(numChannelsDAW);
    idx_internal_read.resize(numChannelsDAW);
    idx_internal_write.resize(numChannelsDAW);
    idx_output.resize(numChannelsDAW);
    isReady.resize(numChannelsDAW);

}

FifoBuffer::~FifoBuffer() {}



void FifoBuffer::write(const float* samples, bool isInputFifo, int currentChannel) {

    if (muted)
    {
        isReady[currentChannel] = true;
        return;
    }
    int offset = 0;
    //for input fifo sample mismatch has to be taken into account
    if (len_internal_buffer[currentChannel] == 0)
    {
        //ADD SAMPLES for preventing mismatch
        //but we do this only in the first round
        if (isInputFifo)
        {
            
            for (int idx_sample_mismatch = -sample_mismatch; idx_sample_mismatch < 0; idx_sample_mismatch++)
            {
                
                internal_buffer[currentChannel][idx_internal_write[currentChannel]] = internal_buffer[currentChannel][internal_buffer[0].size() + idx_sample_mismatch];
                idx_internal_write[currentChannel]++;
            }
            len_internal_buffer[currentChannel] += sample_mismatch;
        }
        else
        {
            //discard sample mismatched added samples
            offset = sample_mismatch;
            //fill up remaining space with new samples
            len_internal_buffer[currentChannel] -= sample_mismatch;
                
        }
    }

    
    int empty_len_in_output_buffer = numOutputSamples_ - idx_internal_write[currentChannel];

    //evaluate whether buffer is full or not
    if (numInputSamples_ >= empty_len_in_output_buffer)
    {
        
        isReady[currentChannel] = true;
    }
    else //less data than needed
    {
        isReady[currentChannel] = false;
        if (idx_output[currentChannel] == numOutputSamples_)
        {
            isReady[currentChannel] = true;
        }
    }
    len_internal_buffer[currentChannel] = numInputSamples_ + len_internal_buffer[currentChannel];
    
    for (int idx_new_data = offset; idx_new_data < numInputSamples_; idx_new_data++)
    {
        internal_buffer[currentChannel][idx_internal_write[currentChannel]] = samples[idx_new_data];
        idx_internal_write[currentChannel]++;
    }
}

void FifoBuffer::write(std::vector<float> & samples, bool isInputFifo, int currentChannel) {

    if (muted)
    {
        isReady[currentChannel] = true;
        return;
    }
    int offset = 0;
    //for input fifo sample mismatch has to be taken into account
    if (len_internal_buffer[currentChannel] == 0)
    {
        //ADD SAMPLES for preventing mismatch
        //but we do this only in the first round
        if (isInputFifo)
        {

            for (int idx_sample_mismatch = -sample_mismatch; idx_sample_mismatch < 0; idx_sample_mismatch++)
            {

                internal_buffer[currentChannel][idx_internal_write[currentChannel]] = internal_buffer[currentChannel][internal_buffer[0].size() + idx_sample_mismatch];
                idx_internal_write[currentChannel]++;
            }
            len_internal_buffer[currentChannel] += sample_mismatch;
        }
        else
        {
            //discard sample mismatched added samples
            offset = sample_mismatch;
            //fill up remaining space with new samples
            len_internal_buffer[currentChannel] -= sample_mismatch;

        }
    }


    int empty_len_in_output_buffer = numOutputSamples_ - idx_internal_write[currentChannel];

    //evaluate whether buffer is full or not
    if (numInputSamples_ >= empty_len_in_output_buffer)
    {

        isReady[currentChannel] = true;
    }
    else //less data than needed
    {
        isReady[currentChannel] = false;
        if (idx_output[currentChannel] == numOutputSamples_)
        {
            isReady[currentChannel] = true;
        }
    }
    len_internal_buffer[currentChannel] = numInputSamples_ + len_internal_buffer[currentChannel];

    for (int idx_new_data = offset; idx_new_data < numInputSamples_; idx_new_data++)
    {
        internal_buffer[currentChannel][idx_internal_write[currentChannel]] = samples[idx_new_data];
        idx_internal_write[currentChannel]++;
    }
}

std::vector<float> FifoBuffer::read(int currentChannel)
{
    if (muted)
    {
        isReady[currentChannel] = false;
        std::vector<float> zerosVector(numOutputSamples_, 0);
        return zerosVector;
    }
    //this is the last fill up of unused data
    //we also need to set the isStillFull to false now
    if (len_internal_buffer[currentChannel] == numOutputSamples_)
    {
        for (; idx_output[currentChannel] < numOutputSamples_; idx_internal_read[currentChannel]++)
        {
            output_buffer[currentChannel][idx_output[currentChannel] ] = internal_buffer[currentChannel][idx_internal_read[currentChannel] ];
            idx_output[currentChannel]++;
        }
        isReady[currentChannel] = false;
        idx_output[currentChannel] = 0;
        idx_internal_read[currentChannel] = 0;
        idx_internal_write[currentChannel] = 0;
        len_internal_buffer[currentChannel] -= numOutputSamples_;
        return output_buffer[currentChannel];
    }

    //there is still more data left to be outputed
    else if (len_internal_buffer[currentChannel] > numOutputSamples_)
    {
        for (; idx_output[currentChannel] < numOutputSamples_; idx_internal_read[currentChannel]++)
        {
                
            output_buffer[currentChannel][idx_output[currentChannel]] = internal_buffer[currentChannel][idx_internal_read[currentChannel]];
            idx_output[currentChannel]++;
        }
        len_internal_buffer[currentChannel] -= numOutputSamples_;
        idx_internal_write[currentChannel] -= numOutputSamples_;
        isReady[currentChannel] = true;
        idx_output[currentChannel] = 0;
        return output_buffer[currentChannel];
    }
    else //less data then a whole sequence, zero pad version
    {
        printf("This case shouldnt occur anymore\n");
        for (; idx_output[currentChannel] < len_internal_buffer[currentChannel]; idx_output[currentChannel]++)
        {
            output_buffer[currentChannel][idx_output[currentChannel]] = internal_buffer[currentChannel][idx_internal_read[currentChannel]];
            idx_internal_read[currentChannel]++;
        }
        idx_internal_write[currentChannel] = 0;
        len_internal_buffer[currentChannel] = 0;
        idx_internal_read[currentChannel] = 0;

        for (; idx_output[currentChannel] < numOutputSamples_; idx_output[currentChannel]++)
        {
            output_buffer[currentChannel][idx_output[currentChannel]] = 0;
        }
        isReady[currentChannel] = false;
        idx_output[currentChannel] = 0;
        idx_internal_read[currentChannel] = 0;
            
        return output_buffer[currentChannel];
    }
}

bool FifoBuffer::numChannelsHasChanged( int numChannels)
{
    if (numChannelsDAW != numChannels)
    {
        return true;
    }
    return false;
}

bool FifoBuffer::blocksizeHasChanged(int numInputSamples_new, int numOutputSamples_new)
{
    if (numInputSamples_ != numInputSamples_new)
    {
        return true;
    }
    if (numOutputSamples_ != numOutputSamples_new)
    {
        return true;
    }
    return false;
}

int FifoBuffer::getLatency()
{
    return sample_mismatch;
}

void FifoBuffer::adaptSettings(int numInputSamples_new, int numOutputSamples_new, int numChannels)
{
    numInputSamples_ = numInputSamples_new;
    numOutputSamples_ = numOutputSamples_new;
    numChannelsDAW = numChannels;

    //estimate the length of the internal buffer
    num_blocks_needed = ceil((float)numOutputSamples_new / (float)numInputSamples_);
    if (numOutputSamples_ == numInputSamples_)
    {
        num_blocks_needed = 1;
    }
    internal_buffer.clear();
    internal_buffer.resize(numChannelsDAW, std::vector<float>(numInputSamples_ * num_blocks_needed));

    output_buffer.clear();
    output_buffer.resize(numChannelsDAW, std::vector<float>(numOutputSamples_));

    len_internal_buffer.clear();
    len_internal_buffer.resize(numChannelsDAW);

    idx_internal_read.clear();
    idx_internal_read.resize(numChannelsDAW);

    idx_internal_write.clear();
    idx_internal_write.resize(numChannelsDAW);

    idx_output.clear();
    idx_output.resize(numChannelsDAW);

    isReady.clear();
    isReady.resize(numChannelsDAW);


    return;
}

void  FifoBuffer::setSampleMismatch(int sample_mismatch_new)
{
    sample_mismatch = sample_mismatch_new;

    if (numInputSamples_ < numOutputSamples_)
    {
        internal_buffer.clear();
        internal_buffer.resize(numChannelsDAW, std::vector<float>(numInputSamples_ * num_blocks_needed + sample_mismatch));
    }
}

void FifoBuffer::calcSampleMismatch()
{
   
    sample_mismatch = (numOutputSamples_ - (numInputSamples_ % numOutputSamples_)) % numOutputSamples_;
    if (numInputSamples_ == numOutputSamples_)
    {
        sample_mismatch = 0;
 
    }
    internal_buffer.clear();
    internal_buffer.resize(numChannelsDAW, std::vector<float>(numInputSamples_ + sample_mismatch));
        
}

bool FifoBuffer::isStillFull(int currentChannel)
{
    return isReady[currentChannel];
}

void FifoBuffer::mute()
{
    muted = false; //todo change
}

void FifoBuffer::printVec(std::vector<float> vec)
{
    for (float i : vec)
    {
        printf("%.0f, ", i);
    }
    printf("\n");
}

