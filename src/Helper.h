#pragma once
#include <vector>
#include <valarray>

struct HPSShelper {
    size_t i;
    size_t idx;
    float ii;
    size_t channel;
    size_t numBlocks;
    size_t numSamplesBlock;
    size_t blockSize;
    size_t start;
    size_t OneSidedFFTBlockSize;
    size_t fftsize;
    int samples;
    int sample;
    int fftBin;
    int count;
    int blockIndex;
    std::vector<float> result;
    std::valarray<std::valarray<float>> result_vBtV;
    std::vector<std::complex<float>> ComplexVector;
    std::vector<float> RealVector;
    std::vector<float> ImagVector;
    std::vector<float> medianLevels;
    std::vector<float> medianlevels;
    std::vector<float> medianSort;
    std::vector<float> outputVector;
    int numSamples;
    float realSample;
    float imagSample;
    float magnitude;
    float phase;
    float sampleValue;
    float medianValue;
    int startSample;
    int endSample;
    std::vector<float> windowValues;
    static std::vector<float> input;
    std::vector<float> FFTin;
    //juce::dsp::WindowingFunction<float> hannWindow;
    std::vector<float> sumWindowVec;
    float sumWindow;
    // init FFT
    int fftOrder;
    juce::dsp::FFT fft;
    // FFTinComplex is the input and FFToutComplex the output for the fft 
    std::vector<std::complex<float>> FFTinComplex;
    std::vector<std::complex<float>> FFToutComplex;
    std::vector<float> FFTreal;
    std::vector<float> FFTimag;

    std::vector<std::complex<float>> IFFToutComplex;
    std::vector<float> thresholdMask;

    std::vector<float> flipped_blockout_blend_Mag;
    std::vector<float> flipped_blockout_blend_Phase;

};