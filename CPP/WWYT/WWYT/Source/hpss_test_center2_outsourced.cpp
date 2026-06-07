#include <JuceHeader.h>
#include <iostream>
#include <complex>
#include <vector>
#include <valarray>
#include <cmath>
#include "odf_ecki.h"
#include "psycho.h"
#include "overlapadd.h"
#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "Params.h"



namespace HPSS

{
	static std::vector<float> flipVector(std::vector<float>& vec, HPSShelper& h)
	{
		h.result = vec;
		std::reverse(h.result.begin(), h.result.end());
		return h.result;
	}

	static std::vector<std::complex<float>> copyRealToComplexVector(const std::vector<float>& RealVector, HPSShelper& h)
	{
		//std::vector<std::complex<float>> ComplexVector(RealVector.size());

		for (h.i = 0; h.i < RealVector.size(); ++h.i) {
			h.realSample = RealVector[h.i];
			h.imagSample = 0.0f;
			h.ComplexVector[h.i] = std::complex<float>(h.realSample, h.imagSample);
		}
		return h.ComplexVector;
	}
	
	static std::vector<float> getRealFromComplexVector(const std::vector<std::complex<float>>& ComplexVector, HPSShelper& h)
	{
		//std::vector<float> RealVector(ComplexVector.size(), 0.0f);
		for (h.i = 0; h.i < ComplexVector.size(); h.i++)
		{
			h.RealVector[h.i] = ComplexVector[h.i].real();
		}
		return h.RealVector;
	}

	static std::vector<float> getImagFromComplexVector(const std::vector<std::complex<float>>& ComplexVector, HPSShelper& h)
	{
		//std::vector<float> ImagVector(ComplexVector.size(), 0.0f);
		for (h.i = 0; h.i < ComplexVector.size(); h.i++)
		{
			h.ImagVector[h.i] = ComplexVector[h.i].imag();
		}
		return h.ImagVector;
	}

	static bool isPowerOfTwo(int num) 
	{
		return (num > 0) && ((num & (num - 1)) == 0);
	}

	static void initStaticBuffer(std::vector<float>& bufferToInit, const size_t numSamples)
	{
		if (bufferToInit.size() != numSamples)
		{
			bufferToInit.resize(numSamples);
			std::fill(bufferToInit.begin(),bufferToInit.end(),0.0f);
		}
	}

	static void initStaticBufferBlock(std::vector<std::vector<float>>& blockToInit, const size_t numSamples, const size_t numChannels, HPSShelper& h)
	{
		if (blockToInit.size() != numChannels || blockToInit[0].size() != numSamples)
		{
			blockToInit.resize(numChannels);
			for (h.channel = 0; h.channel < numChannels; h.channel++)
			{
				blockToInit[h.channel].resize(numSamples);
				std::fill(blockToInit[h.channel].begin(), blockToInit[h.channel].end(), 0.0f);
			}
		}
	}

	static void getMagnitudeAndPhaseBuffers(const std::vector<float>& RealBuffer, const std::vector<float>& ImagBuffer, std::vector<float>& MagnitudeBuffer, std::vector<float>& PhaseBuffer, HPSShelper& h)
	{
		h.numSamples = RealBuffer.size();
		

		for (h.sample = 0; h.sample < h.numSamples; ++h.sample)
		{
			h.realSample = RealBuffer[h.sample];
			h.imagSample = ImagBuffer[h.sample];

			MagnitudeBuffer[h.sample] = std::sqrt(h.imagSample * h.imagSample + h.realSample * h.realSample);
			PhaseBuffer[h.sample] = std::atan2(h.imagSample, h.realSample);
		}
		
	}

	static void getRealAndImagBuffers(const std::vector<float>& MagnitudeBuffer, const std::vector<float>& PhaseBuffer, std::vector<float>& RealBuffer, std::vector<float>& ImagBuffer, HPSShelper& h) {
		h.numSamples = MagnitudeBuffer.size();

		for (h.sample = 0; h.sample < h.numSamples; ++h.sample) {
			h.magnitude = MagnitudeBuffer[h.sample];
			h.phase = PhaseBuffer[h.sample];

			RealBuffer[h.sample] = h.magnitude * std::cos(h.phase);
			ImagBuffer[h.sample] = h.magnitude * std::sin(h.phase);
		}
	}

	static std::vector<float> calculateTimeMedianLevel(const std::vector<std::vector<float>>& inputBlocks, HPSShelper& h) {
		
		h.numBlocks = inputBlocks.size();
		h.numSamplesBlock = inputBlocks.front().size();

		//std::vector<float> medianLevels(numSamplesBlock, 0.0f);
		//std::vector<float> medianSort(numBlocks, 0.0f);

		for (h.start = 0; h.start < h.numSamplesBlock; ++h.start) {
			h.count = 0;
			for (h.blockIndex = 0; h.blockIndex < h.numBlocks; ++h.blockIndex) {
				h.medianSort[h.count++] = inputBlocks[h.blockIndex][h.start];
			}
			std::sort(h.medianSort.begin(), h.medianSort.end());
			if (h.numBlocks % 2 == 0) {
				h.medianLevels[h.start] = 0.5f * (h.medianSort[h.numBlocks / 2 - 1] + h.medianSort[h.numBlocks / 2]);
			}
			else {
				h.medianLevels[h.start] = h.medianSort[h.numBlocks / 2];
			}
		}
		return h.medianLevels;
	}

	static std::vector<float> calculateMovingMedian(const std::vector<float>& inputVector, int windowSize, HPSShelper& h)
	{
		h.numSamples = inputVector.size();
		//std::vector<float> outputVector(inputVector.size(), 0.0f);
		//std::vector<float> medianlevels(numSamples, 0.0f);


		for (h.sample = 0; h.sample < h.numSamples; ++h.sample)
		{

			h.startSample = juce::jmax(0, h.sample - windowSize / 2);
			h.endSample = juce::jmin(h.numSamples - 1, h.sample + windowSize / 2);

			h.windowValues.clear();

			for (h.i = h.startSample; h.i <= h.endSample; ++h.i)
			{
				h.windowValues.push_back(inputVector[h.i]);
			}

			std::sort(h.windowValues.begin(), h.windowValues.end());

			//float medianValue;

			if (windowSize % 2 == 0)
			{
				h.medianValue = 0.5f * (h.windowValues[windowSize / 2 - 1] + h.windowValues[windowSize / 2]);
			}
			else
			{
				h.medianValue = h.windowValues[windowSize / 2];
			}

			h.outputVector[h.sample]= h.medianValue;
		}

		return h.outputVector;
	}

	static void performOneSidedFFT(const std::vector<float>& InputBlock, std::vector<float>& FFTMagnitude, std::vector<float>& FFTPhase, HPSShelper& h)
	{
		//const size_t numSamples = InputBlock.size();
		//const size_t fftSize = juce::nextPowerOfTwo(numSamples);
		//const size_t OneSidedFFTBlockSize = fftSize / 2 + 1;
		//static std::vector<float> input(numSamples);
		h.input = InputBlock;
		//for (size_t i = 0; i < input.size(); i++)
		//{
		//	std::cout << input[i] << " ";
		//}
		//std::cout << std::endl;
		// TODO ALLE: fifo
		//if (HPSS::isPowerOfTwo(numSamples))
		//{
		//	static std::vector<float> input(numSamples);
		//	input = InputBlock;
		//}
		//else
		//{
		//	static std::vector<float> input(numSamples);
		//	input = InputBlock;
		//	// implement fifo
		//}

		// get Hann-Window, normalise = false, so the window max is 1
		juce::dsp::WindowingFunction<float> hannWindow(h.numSamples + 1, juce::dsp::WindowingFunction<float>::hann, false);
		// init Buffer for the results
		//std::vector<float> FFTin(numSamples, 0.0f);
		std::copy(h.input.begin(), h.input.end(), h.FFTin.begin());
		
		// multiply buffer with window
		hannWindow.multiplyWithWindowingTable(h.FFTin.data(), h.numSamples);

		// get the sum of the hannWindow
		//std::vector<float> sumWindowVec(numSamples,1.0f);
		hannWindow.multiplyWithWindowingTable(h.sumWindowVec.data(), h.numSamples);
		h.sumWindow = 0.0f;
		for (h.i = 0; h.i < h.sumWindowVec.size(); h.i++)
		{
			h.sumWindow += h.sumWindowVec[h.i];
			
		}
		// multiply with sum of the window, as we did in Matlab, I don't know why, but JUST DO IT
		for (float& element : h.FFTin)
		{
			element *= h.sumWindow;
		}

		// init FFT
		//const int fftOrder = std::log2(numSamples);
		juce::dsp::FFT fft(h.fftOrder);

		// FFTinComplex is the input and FFToutComplex the output for the fft 
		h.FFTinComplex = HPSS::copyRealToComplexVector(h.FFTin,h);
		//h.FFToutComplex(h.FFTinComplex.size(),std::complex<float>(0.0f, 0.0f));
		fft.perform(h.FFTinComplex.data(),h.FFToutComplex.data(),false);
		h.FFTreal = HPSS::getRealFromComplexVector(h.FFToutComplex,h);
		h.FFTimag = HPSS::getImagFromComplexVector(h.FFToutComplex,h);
		h.FFTreal.resize(h.OneSidedFFTBlockSize);
		h.FFTimag.resize(h.OneSidedFFTBlockSize);
		for (h.i = 0; h.i < h.FFTreal.size(); h.i++)
		{
			h.FFTreal[h.i] = h.FFTreal[h.i] * 2.0f / h.sumWindow;
			h.FFTimag[h.i] = h.FFTimag[h.i] * 2.0f / h.sumWindow;
		}
		h.FFTreal[0] /= 2.0f;
		h.FFTimag[0] /= 2.0f;
		HPSS::getMagnitudeAndPhaseBuffers(h.FFTreal, h.FFTimag, FFTMagnitude, FFTPhase,h);
	}

	static void performInverseFFT(const std::vector<float>& FFTMagnitude, const std::vector<float>& FFTPhase, std::vector<float>& OutputBlock , HPSShelper& h)
	{
		h.fftsize = FFTMagnitude.size();

		// Initialize FFT output buffer with real and imaginary components interleaved
		//std::vector<std::complex<float>> FFToutComplex(h.fftsize);
		for (h.i = 0; h.i < h.fftsize; ++h.i) {
			h.FFToutComplex[h.i] = std::polar(FFTMagnitude[h.i], FFTPhase[h.i]);
		}

		// Perform inverse FFT
		//const int fftOrder = std::log2(h.fftsize);
		juce::dsp::FFT fft(h.fftOrder);
		//std::vector<std::complex<float>> IFFToutComplex(h.fftsize);
		fft.perform(h.FFToutComplex.data(), h.IFFToutComplex.data(), true);

		// Extract real part from complex result
		OutputBlock.resize(h.fftsize);
		for (h.i = 0; h.i < h.fftsize; ++h.i) {
			OutputBlock[h.i] = h.IFFToutComplex[h.i].real();
		}
	}

	static std::vector<float> createPercussiveMask(const std::vector<float>& magblocks_p, const std::vector<float>& magblocks_t, float threshold, HPSShelper& h)
	{
		h.numSamples = magblocks_p.size();

		//std::vector<float> thresholdMask(numSamples, 0.0f);

		for (h. sample = 0; h.sample < h.numSamples; ++h.sample) {
			h.sampleValue = magblocks_p[h.sample];

			h.thresholdMask[h.sample] = (h.sampleValue > magblocks_t[h.sample] * threshold) ? 1.0f : 0.0f;
		}

		return h.thresholdMask;
	}

	static std::valarray<std::valarray<float>> vectorBlockToValarray(const std::vector<std::vector<float>>& inputBlocks, HPSShelper& h)
	{
		h.numBlocks = inputBlocks.size();
		h.blockSize = inputBlocks.front().size();

		//std::valarray<std::valarray<float>> result(h.numBlocks);

		for (h.blockIndex = 0; h.blockIndex < h.numBlocks; ++h.blockIndex) {
			const std::vector<float>& block = inputBlocks[h.blockIndex];
			h.result_vBtV[h.blockIndex] = std::valarray<float>(&block[0], h.blockSize);
		}

		return h.result_vBtV;
	}

	static void appendAndRemoveSamples(std::vector<float>& vec, const std::vector<float>& newData) {
		vec.insert(vec.end(), newData.begin(), newData.end());
		vec.erase(vec.begin(), vec.begin() + newData.size());
	}

	static void appendAndRemoveChannel(std::vector<std::vector<float>>& block, const std::vector<float>& newChannel) 
	{
		block.push_back(newChannel);
		block.erase(block.begin());
	}

	static void updateOdfStream(std::vector<float>& odf_stream, float odf_new)
	{
		odf_stream.erase(odf_stream.begin());
		odf_stream.push_back(odf_new);
		return;
	}

	static void getTwoSided(std::vector<float>& blockout_blend_Mag, std::vector<float>& blockout_blend_Phase, std::vector<float>& blockout_blend_Mag_full, std::vector<float>& blockout_blend_Phase_full, HPSShelper& h)
	{
		h.OneSidedFFTBlockSize = blockout_blend_Mag.size();
		h.flipped_blockout_blend_Mag = HPSS::flipVector(blockout_blend_Mag,h);
		h.flipped_blockout_blend_Phase = HPSS::flipVector(blockout_blend_Phase,h);
		for (h.sample = 0; h.sample < h.OneSidedFFTBlockSize; h.sample++)
		{
			if (h.sample == 0)
			{
				blockout_blend_Mag_full[h.sample] = blockout_blend_Mag[h.sample];
				blockout_blend_Phase_full[h.sample] = blockout_blend_Phase[h.sample];
			}
			else
			{
				if (h.sample == h.OneSidedFFTBlockSize - 1)
				{
					blockout_blend_Mag_full[h.sample] = blockout_blend_Mag[h.sample] / 2.0f;
					blockout_blend_Phase_full[h.sample] = blockout_blend_Phase[h.sample];
				}
				else
				{
					blockout_blend_Mag_full[h.sample] = blockout_blend_Mag[h.sample] / 2.0f;
					blockout_blend_Phase_full[h.sample] = blockout_blend_Phase[h.sample];

					blockout_blend_Mag_full[h.sample + h.OneSidedFFTBlockSize - 1] = h.flipped_blockout_blend_Mag[h.sample] / 2.0f;
					blockout_blend_Phase_full[h.sample + h.OneSidedFFTBlockSize - 1] = -1.0f * h.flipped_blockout_blend_Phase[h.sample];
				}
				
			}
		}
	}

	static void HPSS(juce::AudioBuffer<float>& InputBuffer, HPSSParam& p, HPSShelper& h)
	{
		
		// get number of channels from the inputbuffer, number of samples from the audio device
		
		//const size_t numChannels = InputBuffer.getNumChannels();
		//const size_t numSamples = InputBuffer.getNumSamples();
		//const size_t numChannelBuffer = 2;
		//const size_t numSamplesBuffer = numSamples * numChannelBuffer;
		//const size_t fftSize = juce::nextPowerOfTwo(numSamplesBuffer + 1);

		// calculate Number of Blocks needed for the time filter
		//const float timeDelta = 0.2f;
		//const size_t numBlocks = std::ceil(SampleRate * timeDelta / numSamples);
		//const size_t OneSidedFFTBlockSize = fftSize / 2 + 1;


		// get mono signal
		/*std::vector<float> monoBuffer(numSamples, 0.0f);*/
		for (h.channel = 0; h.channel < p.numChannels; ++h.channel) {
			const float* channelData = InputBuffer.getReadPointer(h.channel);
			for (h.sample = 0; h.sample < p.numSamples; ++h.sample) {
				p.monoBuffer[h.sample] += channelData[h.sample] / p.numChannels;
			}
		}

		// initialize static buffers
		// 
		// the buffer is static, so the next iteration can access the old iteration
		// buffer of two blocks incoming for overlap add
		//static std::vector<float> InputBufferBlock;
		//HPSS::initStaticBuffer(InputBufferBlock, numSamplesBuffer);

		// initialize overlap add buffer
		//static std::vector<std::vector<float>> OLABuffer;
		//HPSS::initStaticBufferBlock(OLABuffer, numSamplesBuffer, numChannels * 3);

		// get all channels of input signal into freq domain to apply mask to
		//static std::vector<std::vector<float>> PsyBlocks;
		//static std::vector<std::vector<float>> PsyBlocksFFTMagnitude;
		//static std::vector<std::vector<float>> PsyBlocksFFTPhase;
		//HPSS::initStaticBufferBlock(PsyBlocks, numSamplesBuffer, numChannels);
		//HPSS::initStaticBufferBlock(PsyBlocksFFTMagnitude, OneSidedFFTBlockSize, numChannels * t0);
		//HPSS::initStaticBufferBlock(PsyBlocksFFTPhase, OneSidedFFTBlockSize, numChannels * t0);
		//std::vector<float> channelVector(numSamples);
		//std::vector<float> FFTMagOut(OneSidedFFTBlockSize, 0.0f);
		//std::vector<float> FFTPhaseOut(OneSidedFFTBlockSize, 0.0f);
		//size_t midIndex = PsyBlocks.front().size() / 2;

		// for every channel of the input buffer, get fft, add channels to OLA Buffer
		for (h.channel = 0; h.channel < p.numChannels; h.channel++)
		{
			const float* channelData = InputBuffer.getReadPointer(h.channel);
			for (h.i = 0; h.i < p.numSamples; h.i++)
			{
				p.channelVector[h.i] = channelData[h.i];
			}

			// copy second half into first half for every channel
			// get new input into second half
			HPSS::appendAndRemoveSamples(p.PsyBlocks[h.channel], p.channelVector);

			// FFT this shizzle
			HPSS::performOneSidedFFT(p.PsyBlocks[h.channel], p.FFTMagOut, p.FFTPhaseOut,h);
			HPSS::appendAndRemoveChannel(p.PsyBlocksFFTMagnitude, p.FFTMagOut);
			HPSS::appendAndRemoveChannel(p.PsyBlocksFFTPhase, p.FFTPhaseOut);
		}

		// buffer for the calculation of the time median filters for phase and magnitude
		//static std::vector<std::vector<float>> FFTMagBlock;
		//HPSS::initStaticBufferBlock(FFTMagBlock, OneSidedFFTBlockSize, numBlocks);
		//static std::vector<std::vector<float>> FFTPhaseBlock;
		//HPSS::initStaticBufferBlock(FFTPhaseBlock, OneSidedFFTBlockSize, numBlocks);

		// buffer for the percussive masks in psychofilt
		//static std::vector<std::vector<float>> percussiveMaskBlock;
		//HPSS::initStaticBufferBlock(percussiveMaskBlock, OneSidedFFTBlockSize, numBlocks);

		// initialize odf values as zero
		//static float odf_mean = 1.0f;
		//static float odf = 0.0f;
		//static float odf_new = 0.0f;
		
		// do the HPSS thingy
		// copy second half of the blockbuffer into the first half
		// get new input into second half
		HPSS::appendAndRemoveSamples(p.InputBufferBlock, p.monoBuffer);

		// perform FFT
		//std::vector<float> FFTMagnitude(OneSidedFFTBlockSize, 0.0f);
		//std::vector<float> FFTPhase(OneSidedFFTBlockSize, 0.0f);

		HPSS::performOneSidedFFT(p.InputBufferBlock, p.FFTMagnitude, p.FFTPhase,h);

		// copy the static blocks to the left and append newest entry
		HPSS::appendAndRemoveChannel(p.FFTMagBlock, p.FFTMagnitude);
		HPSS::appendAndRemoveChannel(p.FFTPhaseBlock, p.FFTPhase);

		// get median level for harmonic mask
		p.magblocks_h = HPSS::calculateTimeMedianLevel(p.FFTMagBlock,h);

		// get percussive mask by moving median over frequency samples
		//size_t medianWindowSize = std::ceil(400 / (SampleRate / OneSidedFFTBlockSize));
		if (p.medianWindowSize == 0)
		{
			p.medianWindowSize = 2;
		}
		p.magblocks_p = HPSS::calculateMovingMedian(p.FFTMagnitude, p.medianWindowSize,h);

		// add the two to get the total magnitude for the bins
		//std::vector<float> magblocks_t(p.magblocks_h.size(), 0.0f);
		for (h.i = 0; h.i < p.magblocks_h.size(); h.i++)
		{
			p.magblocks_t[h.i] = p.magblocks_h[h.i] + p.magblocks_p[h.i];
		}

		// get mask
		//const float threshold = 0.5;
		p.percussiveMask = HPSS::createPercussiveMask(p.magblocks_p,p.magblocks_t, p.threshold,h);
		//std::vector<std::vector<float>> percussiveMask_memory(numBlocks, std::vector<float>(numSamples, 0.0));
		
		if (p.spectSplit) {
			for (h.ii = 1; h.ii <= p.OneSidedFFTBlockSize; ++h.ii)
			{
				p.percussiveMask[(int)h.ii - 1] = p.percussiveMask[(int)h.ii - 1] * p.Bandpass[(int)h.ii - 1];
			}
		}

		// convert to valarray<valarray> for ODF stuff
		p.FFTMagValarray = HPSS::vectorBlockToValarray(p.FFTMagBlock,h);
		p.FFTPhaseValarray = HPSS::vectorBlockToValarray(p.FFTPhaseBlock,h);
		
		//ODF
		ODF::comphaseODF(p.FFTPhaseValarray, p.FFTMagValarray, p.odf_mean, p.odf, p.OneSidedFFTBlockSize, p.numBlocks);
		
		//Sensitivity
		p.odf_new = ODF::sensitivity(p.odf, p.sensitivity);

		//apply odf
		for (int idx = 0; idx < p.percussiveMask.size(); idx++)
		{
			p.percussiveMask[idx] = p.percussiveMask[idx] * p.odf_new;
		}
		updateOdfStream(p.odf_stream, p.odf_new);
		// Applying Psychofilter to percussive Mask
	
		if (p.tweaker <= 0)
		{
			for (h.idx = 0; h.idx < p.percussiveMask.size(); h.idx++)
			{
				p.percussiveMask[h.idx] = (1.0/3.0)*(1.0 - p.tweaker* p.tweaker + p.impact * p.tweaker * p.tweaker * p.percussiveMask[h.idx]);
				
				if (abs(p.percussiveMask[h.idx]) > 1.0 / 3.0)
				{
					p.redflag = true;
					p.percussiveMask[h.idx] = 1.0 / 3.0;
				}
				else if (abs(p.percussiveMask[h.idx]) < 0.0)
				{
					p.percussiveMask[h.idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(p.percussiveMask_memory, p.percussiveMask);
			PSY::psychofilt(p.percussiveMask, p.percussiveMask_memory, p.psymat,0);
		}
		else
		{
			for (h.idx = 0; h.idx < p.percussiveMask.size(); h.idx++)
			{
				p.percussiveMask[h.idx] = (1.0 - p.impact * p.tweaker * p.tweaker * p.percussiveMask[h.idx]);

				if (abs(p.percussiveMask[h.idx]) > 1.0 / 3.0)
				{
					p.redflag = true;
					p.percussiveMask[h.idx] = 1.0 / 3.0;
				}
				else if (abs(p.percussiveMask[h.idx]) < 0.0)
				{
					p.percussiveMask[h.idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(p.percussiveMask_memory, p.percussiveMask);
			PSY::psychofilt(p.percussiveMask, p.percussiveMask_memory, p.psymat,1);

		}

		// initialize output buffers for before ifft and apply mask to it
		//std::vector<std::vector<float>> blockout_blend_Mag;
		//HPSS::initStaticBufferBlock(blockout_blend_Mag, OneSidedFFTBlockSize, numChannels);
		//std::vector<std::vector<float>> blockout_blend_Phase;
		//HPSS::initStaticBufferBlock(blockout_blend_Phase, OneSidedFFTBlockSize, numChannels);
		
		// apply Psycho Mask to Magnidute of input signal
		for (h.channel = 0; h.channel < p.numChannels; h.channel++)
		{
			for (h.fftBin = 0; h.fftBin < p.numSamples; h.fftBin++)
			{
				p.blockout_blend_Mag[h.channel][h.fftBin] = p.PsyBlocksFFTMagnitude[h.channel][h.fftBin] * p.percussiveMask[h.fftBin];
				p.blockout_blend_Phase[h.channel][h.fftBin] = p.PsyBlocksFFTPhase[h.channel][h.fftBin];
			}
			
		}
		
		// TODO ECKI: inverse FFT and stuff
		// dummy blockout_blend, bis geklärt ist, wie wir die psycho-mask applyen
		//std::vector<std::vector<float>> blockout_blend_Mag_full;
		//HPSS::initStaticBufferBlock(blockout_blend_Mag_full, fftSize, numChannels);
		//std::vector<std::vector<float>> blockout_blend_Phase_full;
		//HPSS::initStaticBufferBlock(blockout_blend_Phase_full, fftSize, numChannels);

		// flip onesided FFT again before iFFT
		for (h.channel = 0; h.channel < p.numChannels; h.channel++)
		{
			HPSS::getTwoSided(p.blockout_blend_Mag[h.channel], p.blockout_blend_Phase[h.channel], p.blockout_blend_Mag_full[h.channel], p.blockout_blend_Phase_full[h.channel],h);
		}
		// perform IFFT
		//std::vector<std::vector<float>> IFFTout;
		//HPSS::initStaticBufferBlock(IFFTout, numSamplesBuffer, numChannels);
		for (h.channel = 0; h.channel < p.numChannels; h.channel++)
		{
			HPSS::performInverseFFT(p.blockout_blend_Mag_full[h.channel], p.blockout_blend_Phase_full[h.channel], p.IFFTout[h.channel],h);
			HPSS::appendAndRemoveChannel(p.OLABuffer, p.IFFTout[h.channel]);
		}

		// write into overlap add
		p.outputVector = OLA::overlapadd(p.OLABuffer, p.numChannels, 0.5f);
		for (h.channel = 0; h.channel < p.numChannels; h.channel++)
		{
			float* channelData = InputBuffer.getWritePointer(h.channel);
			for (h.sample = 0; h.sample < InputBuffer.getNumSamples(); h.sample++)
			{
				channelData[h.sample] = p.outputVector[h.channel][h.sample];
			}
		}
	}
}