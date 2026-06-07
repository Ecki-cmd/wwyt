#include <iostream>
#include <vector>

#include "psycho.h"

// Only for testing

void clearConsole() {
    // Print enough newline characters to simulate clearing the console
    for (int i = 0; i < 50; ++i) {
        std::cout << std::endl;
    }
}

void printMatrix(const std::vector<std::vector<double>>& matrix) {
    // Iterate through rows
    clearConsole();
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

using namespace std;
int main() {
    // Psycho test spacec
    double time_ratio = 0.3;
    double frequ_ratio = 0.85;
    int ps_length = 500;
    int fft_length = 256;
    int Fs = 44100;
    int blocks = 100;

    // mask = [ones(fft_length/2,5) zeros(fft_length/2,5),ones(fft_length/2,10)];
    vector<vector<double>> mask(blocks, vector<double>(fft_length/2, 0.0));
    mask[0][0] = 1;
    mask[1][1] = 1;
    mask[2][2] = 1;
    mask[9][63] = 1;
    mask[62][1] = 0;
   // mask[199][19] = 1;
    // Create Pychomatrix
    std::vector<std::vector<std::vector<double>>> pfmatrix;
    int t0;
    tie(pfmatrix,t0) = PSY::psychomat(time_ratio, frequ_ratio, ps_length, fft_length, Fs);
    vector<vector<double>> p_mask(100, vector<double>(fft_length / 2, 0.0));
    vector<vector<double>> p_mask_psy(1, vector<double>(fft_length / 2, 0.0));

    for (int ii = 0; ii < 100; ii++) {
        // Do psycho filt
        p_mask.erase(p_mask.begin());
        p_mask.push_back(mask[ii]);
       // p_mask_psy.erase(p_mask_psy.begin());
        p_mask_psy.push_back(PSY::psychofilt(p_mask, pfmatrix, 0));

        printMatrix(p_mask_psy);
        // blocknew = sigbuff(mask(:,ii),blocknew,2);
        // subplot(2,1,1)
        // surf(pfmatrix(:,:,ii),"EdgeColor","none");
        // imagesc(pfmatrix(:,:,ii));
        // subplot(2,1,2)
        // imagesc(p_mask);
    }
   
    // Plotting
    // surf(p_mask_psy,"EdgeColor","none");
    // title('psychomask')
    // imagesc(p_mask_psy)
    // title('psychomask')
    // colorbar
    // imagesc(mask)
    // title('mask')
    // colorbar

    return 0;
}