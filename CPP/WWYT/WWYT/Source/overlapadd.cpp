#include <vector>

#include "overlapadd.h"

namespace OLA {
    std::vector<std::vector<float>> overlapadd(std::vector<std::vector<float>> &Blocks, float Channel_num, float overlap) {
        float blocklen = round(Blocks[0].size()/2);
        std::vector<std::vector<float>> finalBlock( Channel_num,std::vector<float>(blocklen,0.0));

        //// second half of first Block added
        //for (int i = 0; i < Channel_num; i++) {
        //    for (int j = 0; j < round(blocklen * overlap); j++) {
        //        finalBlock[i][j] = Blocks[i][round(blocklen * (1 - overlap) + j)];
        //    }
        //}

        // second half of first Block added
        for (int i = 0; i < Channel_num; i++) {
            for (int j = 0; j < blocklen; j++) {
                finalBlock[i][j] += Blocks[2 * i][j+blocklen];
            }
        }

        // first half of third Block added
        for (int i = 0; i < Channel_num; i++) {
            for (int j = 0; j < blocklen; j++) {
                finalBlock[i][j] += Blocks[i * 2 + 1][j];
            }
        }

        return finalBlock;
    }
}