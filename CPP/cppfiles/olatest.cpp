#include <iostream>
#include <vector>
#include <cmath>

#include "overlapadd.h"

#define M_PI 3.14159265358979323846

void clearConsole() {
    // Print enough newline characters to simulate clearing the console
    for (int i = 0; i < 50; ++i) {
        std::cout << std::endl;
    }
}

void printMatrix(const std::vector<std::vector<float>>& matrix) {
    // Iterate through rows
    //clearConsole();
    for (const auto& row : matrix) {
        // Iterate through columns in each row
        for (const auto& element : row) {
            // Print each element with a space between columns
            std::cout << element << " ";
        }
        // Move to the next line after each row
        std::cout << std::endl;
    }
}

void printPeriodicHannWindow(const std::vector<std::vector<float>>& periodic_hann_window) {
    int num_vectors = periodic_hann_window.size();
    int vector_length = periodic_hann_window[0].size(); // Assuming all inner vectors have the same length

    for (int i = 0; i < num_vectors; ++i) {
        for (int j = 0; j < vector_length; ++j) {
            std::cout << periodic_hann_window[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

std::vector<std::vector<float>> periodicHannWindow(int vectornumber, int vectorlength) {
    std::vector<std::vector<float>> resultVector;
    resultVector.resize(vectornumber, std::vector<float>(vectorlength));

    for (int i = 0; i < vectornumber; ++i) {
        for (int j = 0; j < vectorlength; ++j) {
            float theta = (2.0f * M_PI * j) / (vectorlength);
            resultVector[i][j] = 0.5f * (1 - cos(theta));
        }
    }

    return resultVector;
}


std::vector<std::vector<float>> extractNestedVectors(const std::vector<std::vector<float>>& nestedVector, int startIndex, int count) {
    std::vector<std::vector<float>> extractedVectors;
    int size = nestedVector.size();

    // Ensure startIndex is within bounds
    startIndex = std::max(0, std::min(startIndex, size - 1));

    // Calculate the end index
    int endIndex = std::min(startIndex + count, size);

    // Extract vectors from startIndex to endIndex
    for (int i = startIndex; i < endIndex; ++i) {
        extractedVectors.push_back(nestedVector[i]);
    }

    return extractedVectors;
}

int main() {
    int numChannels = 1;
    std::vector<std::vector<float>> blocks_of_hans;
    std::vector<std::vector<float>> result;
    std::vector<std::vector<float>> temp;
    int blocks = 32;
    int windowlength = 16;

    blocks_of_hans = periodicHannWindow(blocks*numChannels, windowlength);
    //printPeriodicHannWindow(blocks_of_hans);


    for (int i = 0; i < blocks-numChannels*3; i=i+numChannels)
    {
        temp = extractNestedVectors(blocks_of_hans, i, numChannels*3);
        printPeriodicHannWindow(temp);
        result = OLA::overlapadd(temp, numChannels, 0.5);
        printPeriodicHannWindow(result);
    }
    return 0;
}