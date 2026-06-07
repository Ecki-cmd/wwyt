/*
  ==============================================================================

    HPSS_dummy.cpp
    Created: 17 Apr 2024 3:27:22pm
    Author:  woege

  ==============================================================================
*/

//#include "HPSS_dummy.h"
#include "Params.h"

#ifndef HPSS_LIB
#define HPSS_LIB



namespace HPSS
{
    // input for HPSS is params.channelVector2D [channels x blocksize_plugin]
    // output for HPSS should be params.channelVector2D_OUT [channels x numSamples]
    //
    //
    // can literally be any function as long as it maps:
    //  params.channelVector2D --> params.channelVector2D_OUT
    //
    //
    void HPSS_dummy_func(HPSSParam& params);
}
#endif