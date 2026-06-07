/*
  ==============================================================================

    HPSS_dummy.cpp
    Created: 17 Apr 2024 3:44:45pm
    Author:  woege

  ==============================================================================
*/

#include "HPSS_dummy.h"
namespace HPSS
{
    void HPSS_dummy_func(HPSSParam& params)
    {
        int max_len;
        if (params.blocksize_plugin < params.numSamples)
        {
            max_len = params.blocksize_plugin;
        }
        else
        {
            max_len = params.numSamples;
        }
        for (int channel = 0; channel < params.numChannels; channel++)
        {
            for (int idx = 0; idx < max_len; idx++)
            {
                params.channelVector2D_OUT[channel][idx] = params.channelVector2D[channel][idx];
            }
        }
    }
}