#include "hpss.h"
#include <vector>

HPSS::HPSS(int Fs, int fftlen)
{
	//Define all non predefined Values
	fftlength = fftlen;
	blocksize = (fftlen / 2) + 1;
	BlockHistory = ceil(fs * 0.2 / (fftlen / 2));
	fs = Fs;
	tie(pfmatrix, t0) = PSY::psychomat(time_ratio, freq_ratio, ps_length, fftlen, fs);

	// preallocated arrays
	std::valarray<std::valarray<double>> p_mask(std::valarray < double>(0.0, blocksize), BlockHistory);
	std::valarray<std::valarray<double>> blockout_blend(std::valarray < double>(0.0, fftlen + 1), 1);
}

// Output parameter passen no net..
std::valarray<double> HPSS::HPSSPRocess(std::valarray<std::valarray<double>> blocks, std::valarray<double> fftmag, std::valarray<double> fftphase
)
{
	//blocks = sigbuff(blocknew_mono,blocks,2);
	blocks = blocks.shift(1);
	blocks[BlockHistory - 1] = fftmag;

	//magblocks_h = median(abs(blocks),2);
	std::vector<double> magblocks_h(blocksize, 0);
	std::vector<double> block(0.0, blocksize);
	for (int i = 0; i < blocksize; i++) {
		block.assign(std::begin(blocks[i]), std::end(blocks[i]));
		std::sort(block.begin(), block.end());
		magblocks_h[i] = block[blocksize / 2];
	}

	// TOD0: Die nächstern 3 For-looper können ws in einer gemacht werden

	//fflis = round(config.frequencyFilterLength / (Fs / fft_length));
	//magblocks_p = movmedian(abs(blocknew_mono), fflis, 1);
	int fflis = round(frequencyFilterLength / (fs / fftlength));
	std::vector<double> magblocks_p;
	for (int i = 0; i < blocksize; i++) {
		double sum = 0;
		for (int j = std::max(0, i - fflis + 1); j <= std::min(i + fflis, blocksize- 1); j++) {
			sum += fftmag[j];
		}
		double median = sum / (2 * fflis + 1);
		magblocks_p.push_back(median);
	}

	//magblocks_t = magblocks_p + magblocks_h;
	std::vector<double> magblocks_t(blocksize, 0);
	for (int i = 0; i < blocksize; i++) {
		magblocks_t[i] = magblocks_h[i] + magblocks_p[i];
	}

	//p_mask_new = magblocks_p > (magblocks_t.*config.Contribution_threshold);
	std::vector<double> p_mask_new(blocksize, 0);
	for (int i = 0; i < blocksize; i++) {
		if (magblocks_p[i] > (magblocks_t[i] * Contribution_threshold))
		{
			p_mask_new[i] = 1;
		}
	}

	//TODO fftphase und fftmag buffern (sowie mit blocks)
	ODF::comphaseODF(fftphase, fftmag, odf_mean, mean_len, odf, fftlength / 2, BlockHistory);


}