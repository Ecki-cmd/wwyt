/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <JuceHeader.h>
#include <iostream>
#include "hpss_test_center2.cpp"

//==============================================================================
int main()
{
    const int numChannels = 1;
    const int numSamples = 16;
    const int numBuffers = 30;
    const int SampleRate = 48000;
    const float alpha = 0.1;
    const float blendValue = 1;

    const int onsetlength = 500; //ACHTUNG diese Variable bekommen wir eigentlich vom ProcessEditor
    std::vector<float> odf_stream(onsetlength); 

    int counter = 0;
    juce::AudioBuffer<float> AudioBuffer(numChannels, numSamples);
  
    for (size_t i = 0; i < numBuffers; i++)
    {
        for (size_t channel = 0; channel < numChannels; channel++)
        {
            float* channelData = AudioBuffer.getWritePointer(channel);
        
            for (size_t sample = 0; sample < numSamples; sample++)
            {

                
                //channelData[sample] = std::sin(0.25f*sample*i);
                channelData[sample] = counter;
                counter++;
                std::cout << channelData[sample] << std::endl;
            }
        
        }
        

        HPSS::HPSS(AudioBuffer, SampleRate, alpha, blendValue, odf_stream);
        for (auto& i : odf_stream)
        {
            std::cout << i;
        }
        std::cout << std::endl;
        //odf_stream >> audioProcessor.data
    }
    


    //int order = 4;
    //std::vector<float> channel(std::pow(2, order));
    //for (size_t sample = 0; sample < numSamples; sample++)
    //{

    //    channel[sample] = std::sin(0.25f * sample);
    //    //channelData[sample] = i;
    //    //std::cout << channelData[sample] << std::endl;
    //}
    //juce::dsp::FFT ffttest(order);
    //std::vector<std::complex<float>> channelC = HPSS::copyRealToComplexVector(channel);
    //std::vector<float> fftio(std::pow(2, order),1.0f);
    //std::vector<std::complex<float>> fftioC = HPSS::copyRealToComplexVector(channel);
    //ffttest.perform(channelC.data(), fftioC.data(), false);
    //std::vector<float> fftreal = HPSS::getRealFromComplexVector(fftioC);
    //std::vector<float> fftimag = HPSS::getImagFromComplexVector(fftioC);
    //std::cout << "Real\n";
    //for (size_t n = 0; n < fftreal.size(); n++)
    //{
    //    std::cout << fftreal[n] << " ";
    //}
    //std::cout << "\nImag: \n";
    //for (size_t n = 0; n < fftimag.size(); n++)
    //{
    //    std::cout << fftimag[n] << " ";
    //}

    
    return 0;
}

//int main()
//{
//	size_t numSamples = 16;
//	size_t oneSidedFFTSize = numSamples / 2 + 1;
//	std::vector<float> input(numSamples);
//	std::vector<float> output(numSamples);
//	std::vector<float> FFTmag(oneSidedFFTSize);
//	std::vector<float> FFTphase(oneSidedFFTSize);
//	std::vector<float> FFTmag_full(numSamples);
//	std::vector<float> FFTphase_full(numSamples);
//
//	for (size_t sample = 0; sample < numSamples; sample++)
//	{
//		input[sample] = 1.0f * sample;
//	}	
//	for (size_t sample = 0; sample < numSamples; sample++)
//	{
//		std::cout << input[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	HPSS::performOneSidedFFT(input, FFTmag, FFTphase);
//	for (size_t sample = 0; sample < oneSidedFFTSize; sample++)
//	{
//		std::cout << FFTmag[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	for (size_t sample = 0; sample < oneSidedFFTSize; sample++)
//	{
//		std::cout << FFTphase[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	HPSS::getTwoSided(FFTmag, FFTphase, FFTmag_full, FFTphase_full);
//	for (size_t sample = 0; sample < numSamples; sample++)
//	{
//		std::cout << FFTmag_full[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	for (size_t sample = 0; sample < numSamples; sample++)
//	{
//		std::cout << FFTphase_full[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	HPSS::performInverseFFT(FFTmag_full, FFTphase_full, output);
//	for (size_t sample = 0; sample < numSamples; sample++)
//	{
//		std::cout << output[sample] << " ";
//	}
//	std::cout << "--------" << std::endl;
//	return 0;
//}