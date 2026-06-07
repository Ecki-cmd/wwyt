/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <JuceHeader.h>

#include "FifoBuffer.h"



//==============================================================================
int main (int argc, char* argv[])
{
    

    int iterations = 20; // Number of iterations
    int tmp_block_idx = 0;




    //setup
    int blocksize_plugin = 16;
    FifoBuffer fifo_in(0, blocksize_plugin,2);
    FifoBuffer fifo_out(blocksize_plugin,0,2);


    //prepare2play
    int blocksize_from_DAW = 5;
    int numChannels = 4;

    printf("Blocksize plugin %i\nBlocksize DAW: %i\n", blocksize_plugin, blocksize_from_DAW);
    if (fifo_out.blocksizeHasChanged(blocksize_plugin, blocksize_from_DAW))
    {

        

        //Fifo
        fifo_in.adaptSettings(blocksize_from_DAW, blocksize_plugin,numChannels);
        fifo_out.adaptSettings(blocksize_plugin, blocksize_from_DAW, numChannels);
        fifo_in.calcSampleMismatch();
        int sample_mismatch = fifo_in.getLatency();
        fifo_out.setSampleMismatch(sample_mismatch);

        printf("Sample mismatch: %i\n", sample_mismatch);
        printf("Num blocks: %i\n", fifo_in.num_blocks_needed);
    }   


    //main loop HPSS
    for (int i = 0; i < iterations; ++i) {
        for (int p = 0; p < numChannels; p++)
            {
            std::vector<float> vec;
            printf("CHANNEL %i",p);
            printf("------------------------\n\n");
            
            printf("BLOCKS FROM DAW : ");
            //input block
            for (float j = 1; j <= blocksize_from_DAW; ++j) {
                vec.push_back((p+1)*(i * blocksize_from_DAW + j));
                std::cout << (p+1)*(i * blocksize_from_DAW + j)<< " ";
            }
            std::cout << std::endl;


            
            fifo_in.write(vec,true,p);

            //iterate as long as we have samples
            tmp_block_idx = 0;
            printf("-----------------------\n");
            while(fifo_in.isStillFull(p) == true)
            {
                std::vector<float> latestSamples = fifo_in.read(p);
                printf("        blocks wihtin plugin, iter %i, block %i:  ", i, tmp_block_idx);
                tmp_block_idx++;
                for (float sample : latestSamples) {
                    std::cout << sample << " ";
                }
                std::cout << std::endl;
                //HPSS
                fifo_out.write(latestSamples,false,p);
                
            }

            printf("----------------------\n");
            while (fifo_out.isStillFull(p) == true)
            {
                printf("BLOCKS TO DAW   : ");

                std::vector<float> latestSamples = fifo_out.read(p);
                for (float sample : latestSamples) {
                    std::cout << sample << " ";
                }
                std::cout << std::endl;
            }
            printf("------------------------\n\n");
            
        }
    }        

    
    return 0;
}
