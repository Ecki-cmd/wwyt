#pragma once
#include "funs/psycho.h"
#include "funs/odf.h"
#include <tuple>
#include <valarray>



class HPSS
{
public:
	HPSS(int fs, int fftlen);

	// Output must be the new block
	// Input must the History of blocks, magnitude of fft
	std::valarray<double> HPSSPRocess(std::valarray<std::valarray<double>> blocks, std::valarray<double> fftdata);




private:
	
	int BlockHistory; //Number of Blocks for real time calculation (Fs*time/windowlegth)
	int blocksize;
	int frequencyFilterLength = 400;
	int fs;
	int fftlength;

	//Hpss harmonic/percussive
	float Contribution_threshold = 0.5;
	
	//Psycho
	int t0 = 0;
	float time_ratio = 0.3;
	float freq_ratio = 0.85;
	int ps_length = 50; // in ms
	std::valarray<std::valarray<std::valarray<double>>> pfmatrix;

	//odf
	int odf = 1;


	// preallocated arrays
	std::valarray<std::valarray<double>> p_mask;
	std::valarray<std::valarray<double>> blockout_blend;
	

};