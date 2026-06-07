#pragma once
#include <vector>

namespace OLA {
	/**
	* @brief Adds the correct parts of the blocks together
	*
	* @param Blocks - are the blocks which need to be added
	* @param Channel_num - defines the number of channels
	* @param overlap - is between 1 and 0, typical 0.5 and tells how much the blocks are overlapping
	*/
	std::vector<std::vector<float>> overlapadd(std::vector<std::vector<float>> &Blocks, float Channel_num, float overlap);
}