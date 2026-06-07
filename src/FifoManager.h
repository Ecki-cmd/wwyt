/*
  ==============================================================================

    FifoManger.h
    Created: 10 Apr 2024 2:03:46pm
    Author:  woege

  ==============================================================================
*/

#ifndef FIFOMANAGER_H
#define FIFOMANAGER_H


#include <JuceHeader.h>
#include "FifoBuffer.h"
#include "Params.h"


// Declaration of FifoManager class
class FifoManager {
public:
    // Constructor
    FifoManager();


    int init(int numInputSamples, int numOutputSamples, int numChannels);

    // Method to push samples into FIFO
    void in(juce::AudioBuffer<float>& InputBuffer, HPSSParam& p);

    void readOne(HPSSParam& p);
    void writeOne(HPSSParam& p);
    // Method to retrieve samples from FIFO
    void out(juce::AudioBuffer<float>& InputBuffer, HPSSParam& p);

    
    FifoBuffer fifo_in;
    FifoBuffer fifo_out;
private:

};

#endif // FIFOMANAGER_H

