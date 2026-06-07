#include <vector>
#include <cmath>

#include "psycho.h"

namespace PSY {

    std::vector<std::vector<float>> psychomat(int &t0,int &f0, float ratio_time, float ratio_frequency, float duration, int fft_length, int fs) {
        // Create a Psychoacoustic filter Matrix for Spectralmask in time and freq
        // Frequency span is 1 quinte
        // ratio_frequency : where filter starts in % from frequency pin
        // ratio_time: how many % of duration is attack
        // duration : how long this filter lasts in ms
        duration = round((duration / 1000) * fs / fft_length);
        std::vector<std::vector<float>> psymat(duration, std::vector<float>(duration, 0.0));
        t0 = round(duration * ratio_time);
        f0 = round(duration * ratio_frequency);

        for (int i = 1; i <= duration; i++)
        {
            for (int j = 1; j <= duration; j++)
            {
                if (abs(f0 - i) >= abs(t0 - j))
                {
                    psymat[i-1][j-1] = exp(-abs(f0 - i));
                }
                else
                {
                    psymat[i-1][j-1] = exp(-abs(t0 - j));
                }
            }
        }
        return psymat;
    }

}
