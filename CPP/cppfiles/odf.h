#pragma once


#include <JuceHeader.h>
#include <numeric>
#include <valarray>

#ifndef ODF_LIB_INCLUDED
#define ODF_LIB_INCLUDED

namespace ODF {


    /**
     * @brief Calculates the ODF for the current block.
     *
     * This function calculates the current odf based on the magnitude and phase spectrum
     * The new result gets stored in the output parameter odf and the mean as well as the mean counter gets
     * updated in odf_mean and mean_len.
     *
     * @param yphi values of the phase spectrum of the current block [fftSize+1 x Nblocks]
     * @param ymag  values of the magnitude spectrum of the current block [fftSize+1 x Nblocks]
     * @param odf_mean the current mean of all odf signals
     * @param mean_len the length of the mean list
     * @param odf the value of the current odf
     * @param fftSize length of fft
     * @param Nblocks length of the blocks in temporal directions
     */
    void comphaseODF(std::valarray<std::valarray<double>> yphi, std::valarray<std::valarray<double>> ymag,
        double& odf_mean, int& mean_len, double& odf, const int fftSize_half, const int Nblocks);

    /**
     * @brief behaves as matlabs mod()
     *
     *
     * @param a
     * @param b
     * 
     * @return the remainder
     */
    std::valarray<double> modulo(std::valarray<double> a,double q);



    /**
     * @brief calculates the principle argument of a phase in range  (-pi, pi]
     *
     * calculates the principle argument of a phase in range  (-pi, pi] for a given input phase of any range
     *
     * @param phase_in input value of phase
     * @return the principal argument of the phase in (-pi, pi].
     */
    std::valarray<double> princarg(std::valarray<double> phase_in);


    /**
     * @brief Sensitivity implements the setting for alpha.
     *
     * stretches low or high values more. Open input range. 
     * USE it DIRECTLY after comphaseodf! 
     *
     * @param x output of comphaseodf
     * @param alpha the setting of alpha
     * @return the new odf value
     */
    double sensitivity(double x, double alpha);

    /**
     * @brief Clips the values in a valarray to be within the range [0, 1/3].
     *
     * This function checks if the maximum absolute value in the input valarray
     * exceeds 1/3. If so, it sets a red flag. It then clips values in the valarray
     * to be within the range [0, 1/3].
     *
     * @param p_mask_psy Input valarray to be clipped.
     * @return The clipped valarray. As well as the redflag status
     */
        std::valarray<double> Clipper(std::valarray<double> p_mask_psy, bool& redflag);

} // namespace ODF


#endif // ODF_LIB_INCLUDED