#include <vector>

#include "overlapadd.h"

namespace OLA {
    std::vector<std::vector<float>> overlapadd(std::vector<std::vector<float>> &Blocks, float Channel_num, float overlap) {
        float blocklen = Blocks[0].size();
        std::vector<std::vector<float>> finalBlock( Channel_num,std::vector<float>(blocklen,0.0));

        // second half of first Block added
        for (int i = 0; i < Channel_num; i++) {
            for (int j = 0; j < round(blocklen * overlap); j++) {
                finalBlock[i][j] = Blocks[i][round(blocklen * (1 - overlap) + j)];
            }
        }

        // Second Block added
        for (int i = 0; i < Channel_num; i++) {
            for (int j = 0; j < blocklen; j++) {
                finalBlock[i][j] += Blocks[Channel_num + i][j];
            }
        }

        // first half of third Block added
        for (int i = 0; i < Channel_num; i++) {
            for (int j = round(blocklen * (1 - overlap)); j < blocklen; j++) {
                finalBlock[i][j] += Blocks[2 * Channel_num + i][j - round(blocklen * overlap)];
            }
        }

        return finalBlock;
    }
}