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
#include <chrono>


namespace HPSS

{
	static std::vector<float> flipVector(std::vector<float>& vec)
	{
		std::vector<float> result = vec;
		std::reverse(result.begin(), result.end());
		return result;
	}

	static std::vector<std::complex<float>> copyRealToComplexVector(const std::vector<float>& RealVector)
	{
		std::vector<std::complex<float>> ComplexVector(RealVector.size());
		std::copy(RealVector.begin(), RealVector.end(), ComplexVector.begin());
		return ComplexVector;
	}
	
	static std::vector<float> getRealFromComplexVector(const std::vector<std::complex<float>>& ComplexVector)
	{
		std::vector<float> RealVector(ComplexVector.size());
		std::transform(ComplexVector.begin(), ComplexVector.end(), RealVector.begin(),
			[](const std::complex<float>& c) { return c.real(); });
		return RealVector;
	}

	static std::vector<float> getImagFromComplexVector(const std::vector<std::complex<float>>& ComplexVector)
	{
		std::vector<float> ImagVector(ComplexVector.size());
		std::transform(ComplexVector.begin(), ComplexVector.end(), ImagVector.begin(),
			[](const std::complex<float>& c) { return c.imag(); });
		return ImagVector;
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

	static void initStaticBufferBlock(std::vector<std::vector<float>>& blockToInit, const size_t numSamples, const size_t numChannels)
	{
		if (blockToInit.size() != numChannels || blockToInit[0].size() != numSamples)
		{
			blockToInit.resize(numChannels);
			for (size_t channel = 0; channel < numChannels; channel++)
			{
				blockToInit[channel].resize(numSamples);
				std::fill(blockToInit[channel].begin(), blockToInit[channel].end(), 0.0f);
			}
		}
	}

	static void getMagnitudeAndPhaseBuffers(const std::vector<float>& RealBuffer, const std::vector<float>& ImagBuffer, std::vector<float>& MagnitudeBuffer, std::vector<float>& PhaseBuffer)
	{
		const size_t numSamples = RealBuffer.size();
		std::transform(RealBuffer.begin(), RealBuffer.end(), ImagBuffer.begin(),
			MagnitudeBuffer.begin(),
			[](float real, float imag) { return std::sqrt(real * real + imag * imag); });

		std::transform(RealBuffer.begin(), RealBuffer.end(), ImagBuffer.begin(),
			PhaseBuffer.begin(),
			[](float real, float imag) { return std::atan2(imag, real); });
	}

	static void getRealAndImagBuffers(const std::vector<float>& MagnitudeBuffer, const std::vector<float>& PhaseBuffer, std::vector<float>& RealBuffer, std::vector<float>& ImagBuffer) {
		const size_t numSamples = MagnitudeBuffer.size();
		std::transform(MagnitudeBuffer.begin(), MagnitudeBuffer.end(), PhaseBuffer.begin(),
			RealBuffer.begin(),
			[](float magnitude, float phase) { return magnitude * std::cos(phase); });

		std::transform(MagnitudeBuffer.begin(), MagnitudeBuffer.end(), PhaseBuffer.begin(),
			ImagBuffer.begin(),
			[](float magnitude, float phase) { return magnitude * std::sin(phase); });
	}

	static std::vector<float> calculateTimeMedianLevel(const std::vector<std::vector<float>>& inputBlocks) {
		const size_t numBlocks = inputBlocks.size();

		const size_t numSamplesBlock = inputBlocks.front().size();
		std::vector<float> medianLevels(numSamplesBlock, 0.0f);
		std::vector<float> medianSort(numBlocks, 0.0f);

		for (size_t start = 0; start < numSamplesBlock; ++start) {
			size_t count = 0;
			for (size_t blockIndex = 0; blockIndex < numBlocks; ++blockIndex) {
				medianSort[count++] = inputBlocks[blockIndex][start];
			}
			std::sort(medianSort.begin(), medianSort.end());
			if (numBlocks % 2 == 0) {
				medianLevels[start] = 0.5f * (medianSort[numBlocks / 2 - 1] + medianSort[numBlocks / 2]);
			}
			else {
				medianLevels[start] = medianSort[numBlocks / 2];
			}
		}
		return medianLevels;
	}

	static std::vector<float> calculateMovingMedian(const std::vector<float>& inputVector, int windowSize)
	{
		const int numSamples = inputVector.size();
		std::vector<float> outputVector(inputVector.size(), 0.0f);
		std::vector<float> medianlevels(numSamples, 0.0f);

		for (int sample = 0; sample < numSamples; ++sample)
		{

			int startSample = juce::jmax(0, sample - windowSize / 2);
			int endSample = juce::jmin(numSamples - 1, sample + windowSize / 2);

			std::vector<float> windowValues;

			for (int i = startSample; i <= endSample; ++i)
			{
				windowValues.push_back(inputVector[i]);
			}

			std::sort(windowValues.begin(), windowValues.end());

			float medianValue;

			if (windowSize % 2 == 0)
			{
				medianValue = 0.5f * (windowValues[windowSize / 2 - 1] + windowValues[windowSize / 2]);
			}
			else
			{
				medianValue = windowValues[windowSize / 2];
			}

			outputVector[sample]= medianValue;
		}

		return outputVector;
	}

	static void performOneSidedFFT(HPSSParam& p, const std::vector<float>& InputBlock, std::vector<float>& FFTMagnitude, std::vector<float>& FFTPhase)
	{

		//const size_t numSamples = InputBlock.size();
		//const size_t fftSize = juce::nextPowerOfTwo(numSamples);
		//const size_t OneSidedFFTBlockSize = fftSize / 2 + 1;
		std::vector<float> FFTin(p.numSamplesBuffer);
		FFTin = InputBlock;

		// get Hann-Window, normalise = false, so the window max is 1
		juce::dsp::WindowingFunction<float> hannWindow(p.numSamplesBuffer + 1, juce::dsp::WindowingFunction<float>::hann, false);
		// init Buffer for the results
		
		// multiply buffer with window
		hannWindow.multiplyWithWindowingTable(FFTin.data(), p.numSamplesBuffer);

		// get the sum of the hannWindow
		std::vector<float> sumWindowVec(p.numSamplesBuffer,1.0f);
		hannWindow.multiplyWithWindowingTable(sumWindowVec.data(), p.numSamplesBuffer);
		float sumWindow = std::accumulate(sumWindowVec.begin(), sumWindowVec.end(), 0.0f);
		// multiply with sum of the window, as we did in Matlab, I don't know why, but JUST DO IT
		std::for_each(FFTin.begin(), FFTin.end(), [&sumWindow](float& element) {
			element *= sumWindow;
			});

		// init FFT
		const int fftOrder = std::log2(p.numSamplesBuffer);
		juce::dsp::FFT fft(fftOrder);

		// FFTinComplex is the input and FFToutComplex the output for the fft 
		std::vector<std::complex<float>> FFTinComplex = HPSS::copyRealToComplexVector(FFTin);
		std::vector<std::complex<float>> FFToutComplex(FFTinComplex.size(),std::complex<float>(0.0f, 0.0f));
		fft.perform(FFTinComplex.data(),FFToutComplex.data(),false);
		std::vector<float> FFTreal = HPSS::getRealFromComplexVector(FFToutComplex);
		std::vector<float> FFTimag = HPSS::getImagFromComplexVector(FFToutComplex);
		FFTreal.resize(p.OneSidedFFTBlockSize);
		FFTimag.resize(p.OneSidedFFTBlockSize);
		std::transform(FFTreal.begin(), FFTreal.end(), FFTreal.begin(), [sumWindow](float val) {
			return val * 2.0f / sumWindow;
			});

		std::transform(FFTimag.begin(), FFTimag.end(), FFTimag.begin(), [sumWindow](float val) {
			return val * 2.0f / sumWindow;
			});
		/*for (size_t i = 0; i < FFTreal.size(); i++)
		{
			FFTreal[i] = FFTreal[i] * 2.0f / sumWindow;
			FFTimag[i] = FFTimag[i] * 2.0f / sumWindow;
		}*/
		FFTreal[0] /= 2.0f;
		FFTimag[0] /= 2.0f;
		HPSS::getMagnitudeAndPhaseBuffers(FFTreal, FFTimag, FFTMagnitude, FFTPhase);
	}

	static void performOneSidedFFTRealImag(HPSSParam& p, const std::vector<float>& InputBlock, std::vector<float>& FFTReal, std::vector<float>& FFTImag, std::vector<float>& FFTMagnitude, std::vector<float>& FFTPhase)
	{
		std::vector<float> FFTin(p.numSamplesBuffer);
		FFTin = InputBlock;

		// get Hann-Window, normalise = false, so the window max is 1
		juce::dsp::WindowingFunction<float> hannWindow(p.numSamplesBuffer + 1, juce::dsp::WindowingFunction<float>::hann, false);
		// init Buffer for the results

		// multiply buffer with window
		hannWindow.multiplyWithWindowingTable(FFTin.data(), p.numSamplesBuffer);

		// get the sum of the hannWindow
		std::vector<float> sumWindowVec(p.numSamplesBuffer, 1.0f);
		hannWindow.multiplyWithWindowingTable(sumWindowVec.data(), p.numSamplesBuffer);
		float sumWindow = std::accumulate(sumWindowVec.begin(), sumWindowVec.end(), 0.0f);
		// multiply with sum of the window, as we did in Matlab, I don't know why, but JUST DO IT
		std::for_each(FFTin.begin(), FFTin.end(), [&sumWindow](float& element) {
			element *= sumWindow;
			});

		// init FFT
		const int fftOrder = std::log2(p.numSamplesBuffer);
		juce::dsp::FFT fft(fftOrder);

		// FFTinComplex is the input and FFToutComplex the output for the fft 
		std::vector<std::complex<float>> FFTinComplex = HPSS::copyRealToComplexVector(FFTin);
		std::vector<std::complex<float>> FFToutComplex(FFTinComplex.size(), std::complex<float>(0.0f, 0.0f));
		fft.perform(FFTinComplex.data(), FFToutComplex.data(), false);
		std::vector<float> FFTreal = HPSS::getRealFromComplexVector(FFToutComplex);
		std::vector<float> FFTimag = HPSS::getImagFromComplexVector(FFToutComplex);
		FFTreal.resize(p.OneSidedFFTBlockSize);
		FFTimag.resize(p.OneSidedFFTBlockSize);
		std::transform(FFTreal.begin(), FFTreal.end(), FFTreal.begin(), [sumWindow](float val) {
			return val * 2.0f / sumWindow;
			});

		std::transform(FFTimag.begin(), FFTimag.end(), FFTimag.begin(), [sumWindow](float val) {
			return val * 2.0f / sumWindow;
			});
		/*for (size_t i = 0; i < FFTreal.size(); i++)
		{
			FFTreal[i] = FFTreal[i] * 2.0f / sumWindow;
			FFTimag[i] = FFTimag[i] * 2.0f / sumWindow;
		}*/
		FFTreal[0] /= 2.0f;
		FFTimag[0] /= 2.0f;
		FFTReal = FFTreal;
		FFTImag = FFTimag;
		HPSS::getMagnitudeAndPhaseBuffers(FFTreal, FFTimag, FFTMagnitude, FFTPhase);
	}

	static void performInverseFFT(const std::vector<float>& FFTMagnitude, const std::vector<float>& FFTPhase, std::vector<float>& OutputBlock)
	{
		const size_t fftSize = FFTMagnitude.size();

		// Initialize FFT output buffer with real and imaginary components interleaved
		std::vector<std::complex<float>> FFToutComplex(fftSize);
		std::transform(FFTMagnitude.begin(), FFTMagnitude.end(), FFTPhase.begin(), FFToutComplex.begin(), [](float mag, float phase) {
			return std::polar(mag, phase);
			});

		// Perform inverse FFT
		const int fftOrder = std::log2(fftSize);
		juce::dsp::FFT fft(fftOrder);
		std::vector<std::complex<float>> IFFToutComplex(fftSize);
		fft.perform(FFToutComplex.data(), IFFToutComplex.data(), true);

		// Extract real part from complex result
		OutputBlock.resize(fftSize);
		std::transform(IFFToutComplex.begin(), IFFToutComplex.end(), OutputBlock.begin(), [](const std::complex<float>& complexVal) {
			return complexVal.real();
			});
	}

	static std::vector<float> createPercussiveMask(const std::vector<float>& magblocks_p, const std::vector<float>& magblocks_t, float threshold) 
	{
		const int numSamples = magblocks_p.size();

		std::vector<float> thresholdMask(numSamples, 0.0f);

		for (int sample = 0; sample < numSamples; ++sample) {
			float sampleValue = magblocks_p[sample];

			thresholdMask[sample] = (sampleValue > magblocks_t[sample] * threshold) ? 1.0f : 0.0f;
		}

		return thresholdMask;
	}

	static std::valarray<std::valarray<float>> vectorBlockToValarray(const std::vector<std::vector<float>>& inputBlocks) 
	{
		const size_t numBlocks = inputBlocks.size();
		const size_t blockSize = inputBlocks.front().size();

		std::valarray<std::valarray<float>> result(numBlocks);

		for (size_t blockIndex = 0; blockIndex < numBlocks; ++blockIndex) {
			const std::vector<float>& block = inputBlocks[blockIndex];
			result[blockIndex] = std::valarray<float>(&block[0], blockSize);
		}

		return result;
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

	static void appendAndRemoveOLA(std::vector<std::vector<float>>& block, const std::vector<float>& newBlock, size_t channel)
	{
		//Channels start form 0
		block[channel * 2] = block[channel * 2 + 1];
		block[channel * 2 + 1] = newBlock;
	}

	static void updateOdfStream(std::vector<float>& odf_stream, float odf_new)
	{
		odf_stream.erase(odf_stream.begin());
		odf_stream.push_back(odf_new);
		return;
	}

	static void getTwoSided(std::vector<float>& blockout_blend_Mag, std::vector<float>& blockout_blend_Phase, std::vector<float>& blockout_blend_Mag_full, std::vector<float>& blockout_blend_Phase_full)
	{
		size_t OneSidedFFTBlockSize = blockout_blend_Mag.size();
		std::vector<float> flipped_blockout_blend_Mag = HPSS::flipVector(blockout_blend_Mag);
		std::vector<float> flipped_blockout_blend_Phase = HPSS::flipVector(blockout_blend_Phase);
		for (size_t sample = 0; sample < OneSidedFFTBlockSize; sample++)
		{
			if (sample == 0)
			{
				blockout_blend_Mag_full[sample] = blockout_blend_Mag[sample];
				blockout_blend_Phase_full[sample] = blockout_blend_Phase[sample];
			}
			else
			{
				if (sample == OneSidedFFTBlockSize - 1)
				{
					blockout_blend_Mag_full[sample] = blockout_blend_Mag[sample] / 2.0f;
					blockout_blend_Phase_full[sample] = blockout_blend_Phase[sample];
				}
				else
				{
					blockout_blend_Mag_full[sample] = blockout_blend_Mag[sample] / 2.0f;
					blockout_blend_Phase_full[sample] = blockout_blend_Phase[sample];

					blockout_blend_Mag_full[sample + OneSidedFFTBlockSize - 1] = flipped_blockout_blend_Mag[sample] / 2.0f;
					blockout_blend_Phase_full[sample + OneSidedFFTBlockSize - 1] = -1.0f * flipped_blockout_blend_Phase[sample];
				}
				
			}
		}
	}


	static void HPSS(HPSSParam& p)
	{
		// for every channel of the input buffer, get fft, add channels to OLA Buffer
		std::fill(p.monoBuffer.begin(), p.monoBuffer.end(), 0.0f);
		std::vector<float> FFTRealOut(p.OneSidedFFTBlockSize, 0.0f);
		std::vector<float> FFTImagOut(p.OneSidedFFTBlockSize, 0.0f);
		std::vector<float> FFTRealSum(p.OneSidedFFTBlockSize, 0.0f);
		std::vector<float> FFTImagSum(p.OneSidedFFTBlockSize, 0.0f);

		for (size_t channel = 0; channel < p.numChannels; channel++)
		{
			std::copy(p.channelVector2D[channel].begin(), p.channelVector2D[channel].end(), p.channelVector.begin());
			//p.channelVector = p.channelVector2D[channel];
				
			// copy second half into first half for every channel
			// get new input into second half
			HPSS::appendAndRemoveSamples(p.PsyBlocks[channel], p.channelVector);

			// FFT this shizzle
			HPSS::performOneSidedFFTRealImag(p, p.PsyBlocks[channel], FFTRealOut, FFTImagOut, p.FFTMagOut, p.FFTPhaseOut);
			HPSS::appendAndRemoveChannel(p.PsyBlocksFFTMagnitude, p.FFTMagOut);
			HPSS::appendAndRemoveChannel(p.PsyBlocksFFTPhase, p.FFTPhaseOut);

			for (size_t sample = 0; sample < p.OneSidedFFTBlockSize; sample++)
			{
				FFTRealSum[sample] += FFTRealOut[sample]; // normalize to number of channels?
				FFTImagSum[sample] += FFTImagOut[sample]; // normalize to number of channels?
			}
		}
		HPSS::getMagnitudeAndPhaseBuffers(FFTRealSum, FFTImagSum, p.FFTMagnitude, p.FFTPhase);
		// copy the static blocks to the left and append newest entry
		HPSS::appendAndRemoveChannel(p.FFTMagBlock, p.FFTMagnitude);
		HPSS::appendAndRemoveChannel(p.FFTPhaseBlock, p.FFTPhase);

		// get median level for harmonic mask
		p.magblocks_h = HPSS::calculateTimeMedianLevel(p.FFTMagBlock);

		// get percussive mask by moving median over frequency samples
		if (p.medianWindowSize == 0)
		{
			p.medianWindowSize = 2;
		}
		p.magblocks_p = HPSS::calculateMovingMedian(p.FFTMagnitude, p.medianWindowSize);

		// add the two to get the total magnitude for the bins
		for (size_t i = 0; i < p.magblocks_h.size(); i++)
		{
			p.magblocks_t[i] = p.magblocks_h[i] + p.magblocks_p[i];
		}

		// get mask
		p.percussiveMask = HPSS::createPercussiveMask(p.magblocks_p,p.magblocks_t, p.threshold);
		
		if (p.spectSplit) {
			for (float i = 1; i <= p.OneSidedFFTBlockSize; ++i)
			{
				p.percussiveMask[(int)i - 1] = p.percussiveMask[(int)i - 1] * p.Bandpass[(int)i - 1];
			}
		}

		// convert to valarray<valarray> for ODF stuff
		p.FFTMagValarray = HPSS::vectorBlockToValarray(p.FFTMagBlock);
		p.FFTPhaseValarray = HPSS::vectorBlockToValarray(p.FFTPhaseBlock);
		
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
			for (int idx = 0; idx < p.percussiveMask.size(); idx++)
			{
				p.percussiveMask[idx] = (1.0/3.0) * (1.0 - p.tweaker* p.tweaker + p.impact * p.tweaker * p.tweaker * p.percussiveMask[idx]);
				
				if (abs(p.percussiveMask[idx]) > 1.0 / 2.999)
				{
					p.redflag = true;
				}
				if (p.percussiveMask[idx] > 1.0 / 3.0)
				{
					p.percussiveMask[idx] = 1.0 / 3.0;
				}
				if (p.percussiveMask[idx] < 0.0)
				{
					//p.redflag = true;
					p.percussiveMask[idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(p.percussiveMask_memory, p.percussiveMask);
			PSY::psychofilt(p.percussiveMask, p.percussiveMask_memory, p.psymat,0,p.t0,p.f0);
		}
		else
		{
			for (int idx = 0; idx < p.percussiveMask.size(); idx++)
			{
				p.percussiveMask[idx] = (1.0 / 3.0) * (1.0 - p.impact * p.tweaker * p.tweaker * p.percussiveMask[idx]);

				if (abs(p.percussiveMask[idx]) > 1.0 / 3.0)
				{
					//p.redflag = true;
				}
				if (p.percussiveMask[idx] > 1.0 / 3.0)
				{
					p.percussiveMask[idx] = 1.0 / 3.0;
				}
				if (p.percussiveMask[idx] < 0.0)
				{
					//p.redflag = true;
					p.percussiveMask[idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(p.percussiveMask_memory, p.percussiveMask);
			PSY::psychofilt(p.percussiveMask, p.percussiveMask_memory, p.psymat,1,p.t0,p.f0);

		}

		// apply Psycho Mask to Magnidute of input signal
		for (int channel = 0; channel < p.numChannels; channel++)
		{
			for (int fftBin = 0; fftBin < p.OneSidedFFTBlockSize; fftBin++)
			{
				p.blockout_blend_Mag[channel][fftBin] = p.PsyBlocksFFTMagnitude[channel][fftBin] * p.percussiveMask[fftBin] * 3.0;
				p.blockout_blend_Phase[channel][fftBin] = p.PsyBlocksFFTPhase[channel][fftBin];
			}
			
		}
		
		// flip onesided FFT again before iFFT
		for (size_t channel = 0; channel < p.numChannels; channel++)
		{
			HPSS::getTwoSided(p.blockout_blend_Mag[channel], p.blockout_blend_Phase[channel], p.blockout_blend_Mag_full[channel], p.blockout_blend_Phase_full[channel]);
			//HPSS::getTwoSided(p.PsyBlocksFFTMagnitude[channel], p.blockout_blend_Phase[channel], p.blockout_blend_Mag_full[channel], p.blockout_blend_Phase_full[channel]);
		}
		// perform IFFT
	
		for (size_t channel = 0; channel < p.numChannels; channel++)
		{
			HPSS::performInverseFFT(p.blockout_blend_Mag_full[channel], p.blockout_blend_Phase_full[channel], p.IFFTout[channel]);
			HPSS::appendAndRemoveOLA(p.OLABuffer, p.IFFTout[channel],channel);
		}

		// write into overlap add
		p.outputVector = OLA::overlapadd(p.OLABuffer, p.numChannels, 0.5f);
		for (size_t channel = 0; channel < p.numChannels; channel++)
		{
			if (p.bypass)
			{
				std::copy(p.channelVector2D[channel].begin(), p.channelVector2D[channel].end(), p.channelVector2D_OUT[channel].begin());	
			}
			else
			{
				std::copy(p.outputVector[channel].begin(), p.outputVector[channel].end(), p.channelVector2D_OUT[channel].begin());
			}
			
		}
	}
}