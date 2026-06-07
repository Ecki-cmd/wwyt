#include <vector>
#include "psycho.h"

namespace PSY {

    void  psychofilt(std::vector<float>& psybloc, std::vector<std::vector<float>> &blockMask, std::vector<std::vector<std::vector<float>>> &psymat, int hpflag) {
        // blockMask     mask matrix of current saved HPSS blocks - odf scaled
        // psymat        psychomatrix generated in function psychomat
        // hp_flag       is 1 for harmonic and 0 for percussive    

        int b_len = blockMask[0].size();
        int mat_len = psymat[0].size();
        for (int ii = 0; ii < b_len; ii++) {
            float p_temp = 0;
            for (int jj = 0; jj < mat_len; jj++) {
                for (int kk = 0; kk < b_len; kk++) {
                    float p_temp1 = std::abs(psymat[kk][jj][ii] * (hpflag - blockMask[blockMask.size() - jj - 1][kk] * (2 * hpflag - 1))); // switched blocMask indexing because of row column switch
                    if (p_temp1 > p_temp) {
                        p_temp = p_temp1;
                    }
                }
            }
            psybloc[ii] = hpflag - p_temp * (2 * hpflag - 1);
        }
    }
}