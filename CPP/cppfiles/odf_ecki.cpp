// MyLibrary.cpp

#include "odf_ecki.h"


namespace ODF
{

    void comphaseODF(std::valarray<std::valarray<float>> yphi, std::valarray<std::valarray<float>> ymag,
        float& odf_mean, float& odf, const size_t fftSize_half, const size_t Nblocks)
    {
        
        std::valarray<float> d_phi(fftSize_half);
        std::valarray<float> gamma(fftSize_half);

        std::valarray<float> yphi_shift_0 = yphi[Nblocks-1][std::slice(0, fftSize_half, 1)];
        std::valarray<float> yphi_shift_1 = yphi[Nblocks - 2][std::slice(0, fftSize_half, 1)];
        std::valarray<float> yphi_shift_2 = yphi[Nblocks - 3][std::slice(0, fftSize_half, 1)];

        std::valarray<float> ymag_shift_0 = ymag[Nblocks-1][std::slice(0, fftSize_half, 1)];
        std::valarray<float> ymag_shift_1 = ymag[Nblocks - 2][std::slice(0, fftSize_half, 1)];

        // PHASE METHOD   
        d_phi = ODF::princarg(yphi_shift_0 - 2 * yphi_shift_1 + yphi_shift_2);
        float nu_phi = abs(d_phi).sum() / fftSize_half * 2;

        //COMPLEX METHOD
        gamma = std::sqrt(ymag_shift_0 * ymag_shift_0 + ymag_shift_1 * ymag_shift_1 - ymag_shift_0 * ymag_shift_1 * cos(d_phi));
        float nu_c = gamma.sum() / fftSize_half * 2;

        odf = (odf + nu_phi * nu_c / odf_mean) / 2;
        if (odf < 1)
        {
            odf = 1;
        }


        if (odf > 2)
        {
            odf = 2;
        }
        float odf_vec_entry = nu_phi * nu_c;
        if (odf_vec_entry == 0)
        {
            odf_vec_entry = 1;
        }

        //update the mean
        //mean_len++; //mean_len should be initialized as 0
        //odf_mean = odf_mean * (1 - 1 / mean_len) + (1 / mean_len) * odf_vec_entry;


        //it might be the case that an exponential follower works better
        float exp_decay = 0.6;
        odf_mean = odf_mean * exp_decay + (1 - exp_decay) * odf_vec_entry;

        return;
    }

    std::valarray<float> modulo(std::valarray<float> a, float q)
    {
        std::valarray<float> b = a / q;
        std::valarray<float> b1 = b.apply([](float x) { return x = floor(x); });

        return (b - b1) * q;
    }



    std::valarray<float> princarg(std::valarray<float> phase_in)
    {
        std::valarray<float> phase_out;

        phase_out = ODF::modulo(juce::MathConstants<float>::pi + phase_in, -2 * juce::MathConstants<double>::pi)
            + juce::MathConstants<float>::pi;
        return phase_out;
    }


    float sensitivity(float& odf_in, const float alpha_in)
    {
        float y;
        float x = tanh(odf_in - 1);
        float alpha = alpha_in;

        if (alpha == 0) {
            y = x;
        }
        else if (alpha > 0) {
            alpha = 1 / alpha;
            float x_m = 1 + alpha / sqrt(2);
            float y_m = 0 - alpha / sqrt(2);
            float r = sqrt(1 + 2 * alpha / sqrt(2) + alpha * alpha);

            y = y_m + sqrt(r * r - pow((x - x_m), 2));
        }
        else if (alpha < 0) {
            alpha = 1 / alpha;
            alpha = std::abs(alpha);
            float x_m = 0 - alpha / sqrt(2);
            float y_m = 1 + alpha / sqrt(2);
            float r = sqrt(1 + 2 * alpha / sqrt(2) + alpha * alpha);

            y = y_m - sqrt(r * r - pow((x - x_m), 2));
        }
        return y;
    }

    void Clipper(std::valarray<float>& p_mask_psy, bool& redflag) 
    {

        //clipping flag
        redflag = false;
        if (std::abs(p_mask_psy).max() > 1.0 / 3.0) {
            redflag = true;
        }


        for (float& value : p_mask_psy) {
            if (value < 0) {
                value = 0;
            }
            else if (value > 1.0 / 3.0) {
                value = 1.0 / 3.0;
            }
        }

    }

}
 // namespace MyLibrary
