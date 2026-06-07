/*
  ==============================================================================

    FifoBuffer.h
    Created: 7 Mar 2024 2:51:37pm
    Author:  woege

  ==============================================================================
*/

#pragma once
// FifoBuffer.h
#ifndef FIFO_BUFFER_H
#define FIFO_BUFFER_H

#include <vector>

class FifoBuffer {
public:
    FifoBuffer();
    FifoBuffer(int numInputSamples, int numOutputSamples, int numChannels);
    ~FifoBuffer();

    void write(const float* samples, bool isInputFifo,int currentChannel);
    void write(std::vector<float>& samples, bool isInputFifo, int currentChannel);


    std::vector<float> read(int currentChannel);

    bool FifoBuffer::isStillFull(int currentChannel);

    void printVec(std::vector<float> vec);

    bool FifoBuffer::blocksizeHasChanged(int numInputSamples_new, int numOutputSamples_new);
    bool FifoBuffer::numChannelsHasChanged(int numChannels);
    int FifoBuffer::getLatency();
    void FifoBuffer::adaptSettings(int numInputSamples_new, int numOutputSamples_new, int numChannels);
    void FifoBuffer::calcSampleMismatch();
    void FifoBuffer::setSampleMismatch(int sample_mismatch_new);
    int num_blocks_needed;

    void mute();

private:
    std::vector< std::vector<float> > output_buffer;
    int numOutputSamples_;

    std::vector< std::vector<float> > internal_buffer;

    std::vector<int> len_internal_buffer;

    int numInputSamples_;

    int numChannelsDAW;

    std::vector<int> idx_internal_read;
    std::vector<int> idx_internal_write;
    std::vector<int> idx_output;

    std::vector<bool> isReady;
    bool muted;

    int sample_mismatch;

};

#endif // FIFO_BUFFER_H
