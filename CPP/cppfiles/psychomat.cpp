#include <vector>
#include <cmath>

#include "psycho.h"

namespace PSY {

    std::vector<std::vector<std::vector<float>>> psychomat(int &t0, float ratio_time, float ratio_frequency, float duration, int fft_length, int fs) {
        // Create a Psychoacoustic filter Matrix for Spectralmask in time and freq
        // Frequency span is 1 quinte
        // ratio_frequency : where filter starts in % from frequency pin
        // ratio_time: how many % of duration is attack
        // duration : how long this filter lasts in ms
        duration = round((duration / 1000) * fs / fft_length);
        float windowlength = fft_length / 2 + 1;
        std::vector<std::vector<std::vector<float>>> psymat(windowlength, std::vector<std::vector<float>>(duration, std::vector<float>(windowlength, 0.0)));
        float tau1 = round(duration * ratio_time);
        float tau2 = round(duration * (1 - ratio_time));
        if (tau2 < 1) {
            tau2 = 1;
        }
        for (int k = 0; k < windowlength; k++) {
            // duration_k = round(duration*exp(-k/(windowlength/5)));
            float upper = 3 * round(ratio_frequency * (k + 1)) / 2;   // Quinte
            float tau3 = round((k + 1) - round(ratio_frequency * (k + 1)));
            float tau4 = round(upper - (k + 1));
            if (upper > windowlength) {
                upper = windowlength;
            }
            std::vector<int> fpoints;
            for (int i = round(ratio_frequency * (k + 1)); i < upper; i++) {
                fpoints.push_back(i);
            }
            for (int ii = fpoints[0] - 1; ii <= fpoints[fpoints.size() - 1]; ii++) {
                for (int jj = 0; jj < duration; jj++) {
                    // Time attack/Release
                    if (jj < tau1) {
                        psymat[ii][jj][k] = (1 - exp(-(jj + 1) / (tau1 / 5)));
                    }
                    else {
                        psymat[ii][jj][k] = exp(-((jj + 1) - tau1) / (tau2 / 3));
                    }
                    // Frequency attack/Release
                    if (ii < k) {
                        psymat[ii][jj][k] = psymat[ii][jj][k] * (1 - exp(-((ii + 1) - fpoints[0]) / (tau3 / 5)));
                    }
                    else {
                        psymat[ii][jj][k] = psymat[ii][jj][k] * exp(-(((ii + 1) - (k + 1))) / (tau4 / 5));
                    }
                }
            }
            // psymat[:,:,k]=psymat[:,:,k]./sum(sum(psymat[:,:,k]));
        }
        if (tau1 > 0) {
            t0 = tau1;
        }
        else {
            t0 = 1;
        }
        return psymat;
    }

}
