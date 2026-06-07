#include <tuble>
#include <valarray>
#include <JuceHeader.h>
#include <juce_Windowing.h>
#include <numeric>


#include "odf.h"
#include "psycho.h"
#include "overlapadd.h"



using namespace std;


std::valarray<double> hpss_blocked(std::valarray<double> signal, int fs, int numChannels) // missing Many input vars....
{
	{// pre-defiend variables - they do not change -> Die kommen dann noch wo anders hin
	/****************************************************************************************************************/
		
	//fft-stuff
	int fftlen = 1024; // was war letzte preis?
	float overlap = 0.5;
	int windowlen = 512;
	int blocksize = (fftlen / 2) + 1;

	//HPSS stuff
	float = Contribution_threshold = 0.5
	
	//psycho
	std::valarray<std::valarray<std::valarray<double>>> pfmatrix;
	int t0 = 0;
	float time_ratio = 0.3;
	float freq_ratio = 0.85;
	int ps_length  = 50; // in ms
	tie(pfmatrix, t0) = PSY::psychomat(time_ratio, freq_ratio, ps_length, fftlen, fs); // kann man da besser Rückgabe machen als wie mit tuble? (gute deutsch)

	//Number of Blocks for real time calculation (Fs*time/windowlegth)
	int BlockHistory = ceil(fs * 0.2 / windowlen);

	//odf
	int odf = 1;

	// preallocated arrays
	std::valarray<std::valarray<double>> blocks(std::valarray < double>(0.0, blocksize), BlockHistory);
	std::valarray<std::valarray<double>> p_mask(std::valarray < double>(0.0, blocksize), BlockHistory);
	std::valarray<std::valarray<double>> blockout_blend(std::valarray < double>(0.0, fftlen+1), numChannels);
	std::valarray<std::valarray<double>> signal_out(std::valarray < double>(0.0, fftlen), numChannels*3);
	std::valarray<std::valarray<double>> buffered_signal(std::valarray < double>(0.0, fftlen), numChannels);



	/****************************************************************************************************************/
	}



	//get signal from buffer -> Übergabe wert signal
	/*********************************************
	signal = signal_in();
	**********************************************/


	//buffer signal to get 2 blocks for OLA
	/*********************************************
	buffered_signal = sigbuff(signal,buffered_signal,1);
	**********************************************/
	buffered_signal = buffered_signal.shift(1);
	buffered_signal[numChannels - 1] = signal;


	// Windowing + fft  -> juicinger
	/*********************************************
	blocknew_temp = buffered_signal.*win; % get new block
	blocknew_temp = blocknew_temp * win_scaler;
	blocknew_temp = fft(blocknew_temp,fft_length,1)/sum(win); % fft
	blocknew_temp = blocknew_temp(1:fft_length/2+1,:); % one-sided
	blocknew_temp(2:end-1,:) = 2*blocknew_temp(2:end-1,:);
	**********************************************/
	win = dsp::WindowingFunction(blocksize, dsp::hann); // hmm muss mich noch bis mit juce bschäftigen



	//Psycho delay buffering
	/*********************************************
	blocknew = sigbuff(blocknew_temp,blocknew,2); %buffered because of the psycho delay
	**********************************************/



	//add blocks for HPSS
	/*********************************************
	blocknew_mono =  sum(blocknew_temp,2);
	blocks = sigbuff(blocknew_mono,blocks,2);
	**********************************************/



	//HPSS 
	/*********************************************
	magblocks_h = median(abs(blocks),2);

	fflis = round(config.frequencyFilterLength/(Fs/fft_length));
	magblocks_p = movmedian(abs(blocknew_mono),fflis,1);

	magblocks_t = magblocks_p + magblocks_h;
	**********************************************/









}