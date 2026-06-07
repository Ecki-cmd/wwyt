// MyLibrary.cpp

#include "odf.h"


namespace ODF{


    
    void comphaseODF(std::valarray<std::valarray<double>> yphi, std::valarray<std::valarray<double>> ymag,
                    double& odf_mean, int& mean_len, double& odf, const int fftSize_half, const int Nblocks)
    {
        std::valarray<double> d_phi(fftSize_half);
        std::valarray<double> gamma(fftSize_half);
        

        std::valarray<double> yphi_shift_0 = yphi[Nblocks][std::slice(0, fftSize_half, 1)];
        std::valarray<double> yphi_shift_1 = yphi[Nblocks - 1][std::slice(0, fftSize_half, 1)];
        std::valarray<double> yphi_shift_2 = yphi[Nblocks - 2][std::slice(0, fftSize_half, 1)];

        std::valarray<double> ymag_shift_0 = ymag[Nblocks][std::slice(0, fftSize_half, 1)];
        std::valarray<double> ymag_shift_1 = ymag[Nblocks - 1][std::slice(0, fftSize_half, 1)];
        
  
        // PHASE METHOD   
        d_phi = ODF::princarg(yphi_shift_0 - 2 * yphi_shift_1 + yphi_shift_2);
        double nu_phi = abs(d_phi).sum() / fftSize_half * 2;

        //COMPLEX METHOD
        gamma = std::sqrt(ymag_shift_0 * ymag_shift_0 + ymag_shift_1 * ymag_shift_1 - ymag_shift_0 * ymag_shift_1 * cos(d_phi));
        double nu_c =  gamma.sum() / fftSize_half * 2;

        double odf_new = (odf + nu_phi * nu_c / odf_mean) / 2;
        if (odf_new < 1)
        {
            odf_new = 1;
        }
        

        if (odf > 2)
        {
            odf_new = 2;
        }
        double odf_vec_entry = nu_phi * nu_c;
        if (odf_vec_entry == 0)
        {
            odf_vec_entry = 1;
        }


        //update the mean
        //mean_len++; //mean_len should be initialized as 0
        //odf_mean = odf_mean * (1 - 1 / mean_len) + (1 / mean_len) * odf_vec_entry;


        //it might be the case that an exponential follower works better
        double exp_decay = 0.6;
        odf_mean = odf_mean * exp_decay + (1 - exp_decay) * odf_vec_entry;

        return;
    }

    std::valarray<double> modulo(std::valarray<double> a, double q)
    {
        std::valarray<double> b = a / q;
        std::valarray<double> b1 = b.apply([](double x) { return x = floor(x); });

        return (b - b1) * q;
    }



    std::valarray<double> princarg(std::valarray<double> phase_in)
    {
        std::valarray<double> phase_out;

        phase_out = ODF::modulo(juce::MathConstants<double>::pi + phase_in ,-2 * juce::MathConstants<double>::pi)
                  +  juce::MathConstants<double>::pi;
        return phase_out;
    }


    double sensitivity(double x, double alpha)
    {
        x = tanh(x - 1);
        double y;

        if (alpha == 0) {
            y = x;
        }
        else if (alpha > 0) {
            alpha = 1 / alpha;
            double x_m = 1 + alpha / sqrt(2);
            double y_m = 0 - alpha / sqrt(2);
            double r = sqrt(1 + 2 * alpha / sqrt(2) + alpha * alpha);

            y = y_m + sqrt(r * r - pow((x - x_m), 2));
        }
        else if (alpha < 0) {
            alpha = 1 / alpha;
            alpha = std::abs(alpha);
            double x_m = 0 - alpha / sqrt(2);
            double y_m = 1 + alpha / sqrt(2);
            double r = sqrt(1 + 2 * alpha / sqrt(2) + alpha * alpha);

            y = y_m - sqrt(r * r - pow((x - x_m), 2));
        }
        return y;
    }

    std::valarray<double> Clipper(std::valarray<double> p_mask_psy, bool& redflag) {
        
        //clipping flag
        redflag = false;
        if (std::abs(p_mask_psy).max() > 1.0 / 3.0) {
            redflag = true;
        }


        for (double& value : p_mask_psy) {
            if (value < 0) {
                value = 0;
            }
            else if (value > 1.0 / 3.0) {
                value = 1.0 / 3.0;
            }
        }
        return p_mask_psy;

}


 // namespace MyLibrary
