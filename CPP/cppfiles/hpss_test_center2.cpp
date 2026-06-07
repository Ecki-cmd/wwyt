#include <JuceHeader.h>
#include <iostream>
#include <complex>
#include <vector>
#include <valarray>
#include <cmath>
#include "odf_ecki.h"
#include "psycho.h"
#include "overlapadd.h"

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

		for (size_t i = 0; i < RealVector.size(); ++i) {
			float realSample = RealVector[i];
			float imagSample = 0.0f;
			ComplexVector[i] = std::complex<float>(realSample, imagSample);
		}
		return ComplexVector;
	}
	
	static std::vector<float> getRealFromComplexVector(const std::vector<std::complex<float>>& ComplexVector)
	{
		std::vector<float> RealVector(ComplexVector.size(), 0.0f);
		for (size_t i = 0; i < ComplexVector.size(); i++)
		{
			RealVector[i] = ComplexVector[i].real();
		}
		return RealVector;
	}

	static std::vector<float> getImagFromComplexVector(const std::vector<std::complex<float>>& ComplexVector)
	{
		std::vector<float> ImagVector(ComplexVector.size(), 0.0f);
		for (size_t i = 0; i < ComplexVector.size(); i++)
		{
			ImagVector[i] = ComplexVector[i].imag();
		}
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
		

		for (int sample = 0; sample < numSamples; ++sample)
		{
			float realSample = RealBuffer[sample];
			float imagSample = ImagBuffer[sample];

			MagnitudeBuffer[sample] = std::sqrt(imagSample * imagSample + realSample * realSample);
			PhaseBuffer[sample] = std::atan2(imagSample, realSample);
		}
		
	}

	static void getRealAndImagBuffers(const std::vector<float>& MagnitudeBuffer, const std::vector<float>& PhaseBuffer, std::vector<float>& RealBuffer, std::vector<float>& ImagBuffer) {
		const size_t numSamples = MagnitudeBuffer.size();

		for (size_t sample = 0; sample < numSamples; ++sample) {
			float magnitude = MagnitudeBuffer[sample];
			float phase = PhaseBuffer[sample];

			RealBuffer[sample] = magnitude * std::cos(phase);
			ImagBuffer[sample] = magnitude * std::sin(phase);
		}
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

	static void performOneSidedFFT(const std::vector<float>& InputBlock, std::vector<float>& FFTMagnitude, std::vector<float>& FFTPhase)
	{
		const size_t numSamples = InputBlock.size();
		const size_t fftSize = juce::nextPowerOfTwo(numSamples);
		const size_t OneSidedFFTBlockSize = fftSize / 2 + 1;
		static std::vector<float> input(numSamples);
		input = InputBlock;
		for (size_t i = 0; i < input.size(); i++)
		{
			std::cout << input[i] << " ";
		}
		std::cout << std::endl;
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
		juce::dsp::WindowingFunction<float> hannWindow(numSamples + 1, juce::dsp::WindowingFunction<float>::hann, false);
		// init Buffer for the results
		std::vector<float> FFTin(numSamples, 0.0f);
		std::copy(input.begin(), input.end(), FFTin.begin());
		
		// multiply buffer with window
		hannWindow.multiplyWithWindowingTable(FFTin.data(), numSamples);

		// get the sum of the hannWindow
		std::vector<float> sumWindowVec(numSamples,1.0f);
		hannWindow.multiplyWithWindowingTable(sumWindowVec.data(), numSamples);
		float sumWindow = 0.0f;
		for (size_t i = 0; i < sumWindowVec.size(); i++)
		{
			sumWindow += sumWindowVec[i];
			
		}
		// multiply with sum of the window, as we did in Matlab, I don't know why, but JUST DO IT
		for (float& element : FFTin)
		{
			element *= sumWindow;
		}

		// init FFT
		const int fftOrder = std::log2(numSamples);
		juce::dsp::FFT fft(fftOrder);

		// FFTinComplex is the input and FFToutComplex the output for the fft 
		std::vector<std::complex<float>> FFTinComplex = HPSS::copyRealToComplexVector(FFTin);
		std::vector<std::complex<float>> FFToutComplex(FFTinComplex.size(),std::complex<float>(0.0f, 0.0f));
		fft.perform(FFTinComplex.data(),FFToutComplex.data(),false);
		std::vector<float> FFTreal = HPSS::getRealFromComplexVector(FFToutComplex);
		std::vector<float> FFTimag = HPSS::getImagFromComplexVector(FFToutComplex);
		FFTreal.resize(OneSidedFFTBlockSize);
		FFTimag.resize(OneSidedFFTBlockSize);
		for (size_t i = 0; i < FFTreal.size(); i++)
		{
			FFTreal[i] = FFTreal[i] * 2.0f / sumWindow;
			FFTimag[i] = FFTimag[i] * 2.0f / sumWindow;
		}
		FFTreal[0] /= 2.0f;
		FFTimag[0] /= 2.0f;
		HPSS::getMagnitudeAndPhaseBuffers(FFTreal, FFTimag, FFTMagnitude, FFTPhase);
	}

	static void performInverseFFT(const std::vector<float>& FFTMagnitude, const std::vector<float>& FFTPhase, std::vector<float>& OutputBlock)
	{
		const size_t fftSize = FFTMagnitude.size();

		// Initialize FFT output buffer with real and imaginary components interleaved
		std::vector<std::complex<float>> FFToutComplex(fftSize);
		for (size_t i = 0; i < fftSize; ++i) {
			FFToutComplex[i] = std::polar(FFTMagnitude[i], FFTPhase[i]);
		}

		// Perform inverse FFT
		const int fftOrder = std::log2(fftSize);
		juce::dsp::FFT fft(fftOrder);
		std::vector<std::complex<float>> IFFToutComplex(fftSize);
		fft.perform(FFToutComplex.data(), IFFToutComplex.data(), true);

		// Extract real part from complex result
		OutputBlock.resize(fftSize);
		for (size_t i = 0; i < fftSize; ++i) {
			OutputBlock[i] = IFFToutComplex[i].real();
		}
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

	static void HPSS(const juce::AudioSampleBuffer& InputBuffer, const int SampleRate, const float alpha, const float blendValue, std::vector<float>& odf_stream)
	{
		// get number of channels from the inputbuffer, number of samples from the audio device

		const size_t numChannels = InputBuffer.getNumChannels();
		const size_t numSamples = InputBuffer.getNumSamples();
		const size_t numChannelBuffer = 2;
		const size_t numSamplesBuffer = numSamples * numChannelBuffer;
		const size_t fftSize = juce::nextPowerOfTwo(numSamplesBuffer + 1);

		// calculate Number of Blocks needed for the time filter
		const float timeDelta = 0.2f;
		const size_t numBlocks = std::ceil(SampleRate * timeDelta / numSamples);
		const size_t OneSidedFFTBlockSize = fftSize / 2 + 1;

		// TODO NIKLAS: get t0 from psychomatrix
		const float ps_length = 50;
		const float time_ratio = 0.3;
		const float frequ_ratio = 0.85;
		int t0;
		std::vector<std::vector<std::vector<float>>> psymat;
		psymat = PSY::psychomat(t0, time_ratio, frequ_ratio, ps_length, fftSize, SampleRate);

		// get mono signal
		std::vector<float> monoBuffer(numSamples, 0.0f);
		for (int channel = 0; channel < numChannels; ++channel) {
			const float* channelData = InputBuffer.getReadPointer(channel);
			for (int sample = 0; sample < numSamples; ++sample) {
				monoBuffer[sample] += channelData[sample] / numChannels;
			}
		}

		// initialize static buffers
		// 
		// the buffer is static, so the next iteration can access the old iteration
		// buffer of two blocks incoming for overlap add
		static std::vector<float> InputBufferBlock;
		HPSS::initStaticBuffer(InputBufferBlock, numSamplesBuffer);

		// initialize overlap add buffer
		static std::vector<std::vector<float>> OLABuffer;
		HPSS::initStaticBufferBlock(OLABuffer, numSamplesBuffer, numChannels * 3);

		// get all channels of input signal into freq domain to apply mask to
		static std::vector<std::vector<float>> PsyBlocks;
		static std::vector<std::vector<float>> PsyBlocksFFTMagnitude;
		static std::vector<std::vector<float>> PsyBlocksFFTPhase;
		HPSS::initStaticBufferBlock(PsyBlocks, numSamplesBuffer, numChannels);
		HPSS::initStaticBufferBlock(PsyBlocksFFTMagnitude, OneSidedFFTBlockSize, numChannels * t0);
		HPSS::initStaticBufferBlock(PsyBlocksFFTPhase, OneSidedFFTBlockSize, numChannels * t0);
		std::vector<float> channelVector(numSamples);
		std::vector<float> FFTMagOut(OneSidedFFTBlockSize, 0.0f);
		std::vector<float> FFTPhaseOut(OneSidedFFTBlockSize, 0.0f);
		size_t midIndex = PsyBlocks.front().size() / 2;

		// for every channel of the input buffer, get fft, add channels to OLA Buffer
		for (size_t channel = 0; channel < numChannels; channel++)
		{
			const float* channelData = InputBuffer.getReadPointer(channel);
			for (size_t i = 0; i < numSamples; i++)
			{
				channelVector[i] = channelData[i];
			}

			// copy second half into first half for every channel
			// get new input into second half
			HPSS::appendAndRemoveSamples(PsyBlocks[channel], channelVector);

			// FFT this shizzle
			HPSS::performOneSidedFFT(PsyBlocks[channel], FFTMagOut, FFTPhaseOut);
			HPSS::appendAndRemoveChannel(PsyBlocksFFTMagnitude, FFTMagOut);
			HPSS::appendAndRemoveChannel(PsyBlocksFFTPhase, FFTPhaseOut);
		}

		// buffer for the calculation of the time median filters for phase and magnitude
		static std::vector<std::vector<float>> FFTMagBlock;
		HPSS::initStaticBufferBlock(FFTMagBlock, OneSidedFFTBlockSize, numBlocks);
		static std::vector<std::vector<float>> FFTPhaseBlock;
		HPSS::initStaticBufferBlock(FFTPhaseBlock, OneSidedFFTBlockSize, numBlocks);

		// buffer for the percussive masks in psychofilt
		static std::vector<std::vector<float>> percussiveMaskBlock;
		HPSS::initStaticBufferBlock(percussiveMaskBlock, OneSidedFFTBlockSize, numBlocks);

		// initialize odf values as zero
		static float odf_mean = 1.0f;
		static float odf = 0.0f;
		static float odf_new = 0.0f;
		
		// do the HPSS thingy
		// copy second half of the blockbuffer into the first half
		// get new input into second half
		HPSS::appendAndRemoveSamples(InputBufferBlock, monoBuffer);

		// perform FFT
		std::vector<float> FFTMagnitude(OneSidedFFTBlockSize, 0.0f);
		std::vector<float> FFTPhase(OneSidedFFTBlockSize, 0.0f);

		HPSS::performOneSidedFFT(InputBufferBlock, FFTMagnitude, FFTPhase);

		// copy the static blocks to the left and append newest entry
		HPSS::appendAndRemoveChannel(FFTMagBlock, FFTMagnitude);
		HPSS::appendAndRemoveChannel(FFTPhaseBlock, FFTPhase);

		// get median level for harmonic mask
		std::vector<float> magblocks_h = HPSS::calculateTimeMedianLevel(FFTMagBlock);

		// get percussive mask by moving median over frequency samples
		size_t medianWindowSize = std::ceil(400 / (SampleRate / OneSidedFFTBlockSize));
		if (medianWindowSize == 0)
		{
			medianWindowSize = 2;
		}
		std::vector<float> magblocks_p = HPSS::calculateMovingMedian(FFTMagnitude, medianWindowSize);

		// add the two to get the total magnitude for the bins
		std::vector<float> magblocks_t(magblocks_h.size(), 0.0f);
		for (size_t i = 0; i < magblocks_h.size(); i++)
		{
			magblocks_t[i] = magblocks_h[i] + magblocks_p[i];
		}

		// get mask
		const float threshold = 0.5;
		std::vector<float> percussiveMask = HPSS::createPercussiveMask(magblocks_p, magblocks_t, threshold);
		std::vector<std::vector<float>> percussiveMask_memory(numBlocks, std::vector<float>(numSamples, 0.0));
		// Halfy done....
		// TODO NIKLAS: Add slider value for bandpass - Will be finished when this testcenter gets into the Plugin Project
		// Function to calc Bandpass
		int maxf_inBins;
		int minf_inBins;
		float maxf = 22000; // Only placeholder for slider value - will be changed wenn ma des ins Pluginproject portieren
		float minf = 20;

		maxf_inBins = ceil(maxf / (22000.0f / numSamplesBuffer)); // linear to bin convertion
		minf_inBins = ceil(minf / (22000.0f / numSamplesBuffer)); // linear to bin convertion
		
		//calculate bandpass new when value changed -> this will be done outside the hpss
		std::vector<float> Bandpass(numSamplesBuffer, 1);
		int bandpass_order = 5;
		bool calcBandpass = true; // this is also placeholder for value from checkboxgui
		if (calcBandpass)
		{
			for (float i = 1; i <= numSamplesBuffer; ++i)
			{
				Bandpass[(int)i - 1] = sqrt(1 / (1 + pow((i / maxf_inBins), (2.0 * bandpass_order)))); // Lowpass
				Bandpass[(int)i - 1] = Bandpass[(int)i - 1] * sqrt(1 / (1 + pow((minf_inBins / i), (2.0 * bandpass_order)))); // Highpass * lowpass = Bandpass
				percussiveMask[(int)i - 1] = percussiveMask[(int)i - 1] * Bandpass[(int)i - 1];
			}
		}

		// convert to valarray<valarray> for ODF stuff
		std::valarray<std::valarray<float>> FFTMagValarray = HPSS::vectorBlockToValarray(FFTMagBlock);
		std::valarray<std::valarray<float>> FFTPhaseValarray = HPSS::vectorBlockToValarray(FFTPhaseBlock);
		
		//ODF
		ODF::comphaseODF(FFTPhaseValarray, FFTMagValarray, odf_mean, odf, OneSidedFFTBlockSize, numBlocks);
		
		//Sensitivity
		odf_new = ODF::sensitivity(odf, alpha);
		
		//apply odf
		for (int idx = 0; idx < percussiveMask.size(); idx++)
		{
			percussiveMask[idx] = percussiveMask[idx] * odf_new;
		}
		updateOdfStream(odf_stream, odf_new);

		// Applying Psychofilter to percussive Mask
		float blend_val = 0.5; // placeholder for Slidervalue
		float blend_amp = 0.6; //placeholder for Slidervalue
		bool redflag = false;
		if (blend_val <= 0)
		{
			for (int idx = 0; idx < percussiveMask.size(); idx++)
			{
				percussiveMask[idx] = (1.0/3.0)*(1.0 - blend_val*blend_val + blend_amp * blend_val * blend_val * percussiveMask[idx]);				
				
				if (abs(percussiveMask[idx]) > 1.0 / 3.0)
				{
					redflag = true;
					percussiveMask[idx] = 1.0 / 3.0;
				}
				else if (abs(percussiveMask[idx]) < 0.0)
				{
					percussiveMask[idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(percussiveMask_memory, percussiveMask);
			PSY::psychofilt(percussiveMask, percussiveMask_memory, psymat,0);
		}
		else
		{
			for (int idx = 0; idx < percussiveMask.size(); idx++)
			{
				percussiveMask[idx] = (1.0 - blend_amp * blend_val * blend_val * percussiveMask[idx]);

				if (abs(percussiveMask[idx]) > 1.0 / 3.0)
				{
					redflag = true;
					percussiveMask[idx] = 1.0 / 3.0;
				}
				else if (abs(percussiveMask[idx]) < 0.0)
				{
					percussiveMask[idx] = 0.0;
				}
			}
			HPSS::appendAndRemoveChannel(percussiveMask_memory, percussiveMask);
			PSY::psychofilt(percussiveMask, percussiveMask_memory, psymat,1);

		}

		// initialize output buffers for before ifft and apply mask to it
		std::vector<std::vector<float>> blockout_blend_Mag;
		HPSS::initStaticBufferBlock(blockout_blend_Mag, OneSidedFFTBlockSize, numChannels);
		std::vector<std::vector<float>> blockout_blend_Phase;
		HPSS::initStaticBufferBlock(blockout_blend_Phase, OneSidedFFTBlockSize, numChannels);
		
		// apply Psycho Mask to Magnidute of input signal
		for (int channel = 0; channel < numChannels; channel++)
		{
			for (int fftBin = 0; fftBin < numSamples; fftBin++)
			{
				blockout_blend_Mag[channel][fftBin] = PsyBlocksFFTMagnitude[channel][fftBin] * percussiveMask[fftBin];
				blockout_blend_Phase[channel][fftBin] = PsyBlocksFFTPhase[channel][fftBin];
			}
			
		}
		
		// TODO ECKI: inverse FFT and stuff
		// dummy blockout_blend, bis geklärt ist, wie wir die psycho-mask applyen
		std::vector<std::vector<float>> blockout_blend_Mag_full;
		HPSS::initStaticBufferBlock(blockout_blend_Mag_full, fftSize, numChannels);
		std::vector<std::vector<float>> blockout_blend_Phase_full;
		HPSS::initStaticBufferBlock(blockout_blend_Phase_full, fftSize, numChannels);

		// flip onesided FFT again before iFFT
		for (size_t channel = 0; channel < numChannels; channel++)
		{
			HPSS::getTwoSided(blockout_blend_Mag[channel], blockout_blend_Phase[channel], blockout_blend_Mag_full[channel], blockout_blend_Phase_full[channel]);
		}
		// write into OLA Buffer
		std::vector<std::vector<float>> IFFTout;
		HPSS::initStaticBufferBlock(IFFTout, numSamplesBuffer, numChannels);
		for (size_t channel = 0; channel < numChannels; channel++)
		{
			HPSS::performInverseFFT(blockout_blend_Mag_full[channel], blockout_blend_Phase_full[channel], IFFTout[channel]);
			HPSS::appendAndRemoveChannel(OLABuffer, IFFTout[channel]);
		}
	}
}