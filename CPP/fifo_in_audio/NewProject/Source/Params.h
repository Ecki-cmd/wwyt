#pragma once
#include <vector>
#include <valarray>

struct HPSSParam {

    //FIFO and general stuff
    int blocksize_plugin; // Todo: init
    std::vector<std::vector<float>> channelVector2D; // Todo: init
    std::vector<std::vector<float>> channelVector2D_OUT;



    // psycho params
    std::vector<std::vector<std::vector<float>>> psymat;
    int t0 = 1;
    // GUI params
    int blocksize;
    float impact = 1.0;
    float sensitivity = 1.0;
    float tweaker = 0.0;
    float minf = 20;
    float maxf = 22000;
    std::vector<float> Bandpass;
    std::vector<float> odf_stream;
    bool bypass;
    bool spectSplit;
    bool calcBandpass;
    // Sample Rate
    int fs;
    // HPSS parameters
    const float timeDelta = 0.2f;
    size_t numChannels;
    size_t numSamples;
    const size_t numChannelBuffer = 2;
    size_t numSamplesBuffer;
    size_t fftSize;
    size_t numBlocks;
    size_t OneSidedFFTBlockSize;
    std::vector<float> monoBuffer;
    std::vector<float> InputBufferBlock;
    std::vector<std::vector<float>> OLABuffer;
    std::vector<std::vector<float>> PsyBlocks;
    std::vector<std::vector<float>> PsyBlocksFFTMagnitude;
    std::vector<std::vector<float>> PsyBlocksFFTPhase;
    std::vector<float> channelVector;
    std::vector<float> FFTMagOut;
    std::vector<float> FFTPhaseOut;
    size_t midIndex;
    std::vector<std::vector<float>> FFTMagBlock;
    std::vector<std::vector<float>> FFTPhaseBlock;
    std::vector<std::vector<float>> percussiveMaskBlock;
    float odf_mean = 1.0f;
    float odf = 0.0f;
    float odf_new = 0.0f;
    std::vector<float> FFTMagnitude;
    std::vector<float> FFTPhase;
    std::vector<float> magblocks_h;
    size_t medianWindowSize;
    std::vector<float> magblocks_p;
    std::vector<float> magblocks_t;
    float threshold = 0.5;
    std::vector<float> percussiveMask;
    std::vector<std::vector<float>> percussiveMask_memory;
    bool redflag;
    std::vector<std::vector<float>> blockout_blend_Mag;
    std::vector<std::vector<float>> blockout_blend_Phase;
    std::vector<std::vector<float>> blockout_blend_Mag_full;
    std::vector<std::vector<float>> blockout_blend_Phase_full;
    std::vector<std::vector<float>> IFFTout;
    std::vector<std::vector<float>> outputVector;
    std::valarray<std::valarray<float>> FFTMagValarray;
    std::valarray<std::valarray<float>> FFTPhaseValarray;
    int counter;
};