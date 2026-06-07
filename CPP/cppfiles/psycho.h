#include <vector>


namespace PSY {

    /**
    * @brief Creats a psychoiacustic filter for each frequency bin.
    *
    * @param t0 - latency of Psychofilter
    * @param ratio_time - how many % of duration is attack
    * @param ratio_frequency - where filter starts in % from frequency pin
    * @param duration - length of the filter in ms
    * @param fft_length - length of fft
    * @param fs - sampling frequency
    */
    std::vector<std::vector<std::vector<float>>> psychomat(int &t0, float ratio_time, float ratio_frequency,
        float duration, int fft_length, int fs);

    /**
    * @brief Creats a psychoiacustic filter for each frequency bin.
    *
    * @param bsyblock      reutrn value
    * @param blockMask     mask matrix of current saved HPSS blocks - odf scaled
    * @param psymat        psychomatrix generated in function psychomat
    * @param hp_flag       is 1 for harmonic and 0 for percussive
    */
    void psychofilt(std::vector<float>& psybloc, std::vector<std::vector<float>> &blockMask,
        std::vector<std::vector<std::vector<float>>> &psymat, int hpflag);



}