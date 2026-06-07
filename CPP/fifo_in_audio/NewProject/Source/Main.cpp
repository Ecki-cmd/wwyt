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
    
    //simulation params
    int iterations = 4; // Number of iterations
    int tmp_block_idx = 0;


    

    //setup
    int blocksize_plugin = 6;
    int channels = 3;
    FifoBuffer fifo_in(0, blocksize_plugin, channels);
    FifoBuffer fifo_out(blocksize_plugin,0, channels);


    //------------prepare2play
    int blocksize_from_DAW = 20;
    printf("Blocksize plugin %i\nBlocksize DAW: %i\n", blocksize_plugin, blocksize_from_DAW);
    if (fifo_out.blocksizeHasChanged(blocksize_plugin, blocksize_from_DAW) || fifo_out.numChannelsHasChanged(channels))
    {
        fifo_in.adaptSettings(blocksize_from_DAW, blocksize_plugin, channels);
        fifo_out.adaptSettings(blocksize_plugin, blocksize_from_DAW, channels);

        fifo_in.calcSampleMismatch();
        int sample_mismatch = fifo_in.getLatency();
        fifo_out.setSampleMismatch(sample_mismatch);

        int latency = sample_mismatch; //write to DAW
        
        printf("Sample mismatch: %i\n", sample_mismatch);
        printf("Num blocks: %i\n", fifo_in.num_blocks_needed);
    }  
    //------------


    //------------main loop HPSS

    //iteration over datastream
    for (int i = 0; i < iterations; ++i) {

        //iteration over channles
        for (int p = 0; p < channels; ++p) {

            //data creation (you can ignore this)
            std::vector<float> input_data_of_current_channel;
            printf("\n");
            printf("------------------------------------------------------------------------\n\n");
            printf("CHANNEL: %i\n", p);
            printf("    BLOCKS FROM DAW : ");
            //input block
            for (float j = 1; j <= blocksize_from_DAW; ++j) {
                input_data_of_current_channel.push_back((p + 1)*(i * blocksize_from_DAW + j));
                std::cout << (p + 1) * (i * blocksize_from_DAW + j) << " ";
            }
            std::cout << std::endl;


            //mute plugin if different settings
            int current_sample_length = input_data_of_current_channel.size();
            int current_channels = channels; //read second dimension size of input (get channels)
            if (fifo_out.blocksizeHasChanged(blocksize_plugin, current_sample_length) || fifo_out.numChannelsHasChanged(current_channels))
            {
                fifo_in.adaptSettings(blocksize_from_DAW, blocksize_plugin, channels);
                fifo_out.adaptSettings(blocksize_plugin, blocksize_from_DAW, channels);
                fifo_in.mute();
                fifo_out.mute();
            }
            const float* samples = input_data_of_current_channel.data();



            fifo_in.write(samples, true,p);

            //iterate as long as we have samples

            tmp_block_idx = 0; //a variable for printing
            printf("    -----------------------\n");
            while (fifo_in.isStillFull(p) == true)
            {
                std::vector<float> input_data_for_plugin_internal = fifo_in.read(p);

                // HPSS PROCESSING


                printf("        blocks within plugin, iter %i, block %i:  ", i, tmp_block_idx);
                tmp_block_idx++;
                for (float sample : input_data_for_plugin_internal) {
                    std::cout << sample << " ";
                }
                std::cout << std::endl;

                fifo_out.write(input_data_for_plugin_internal, false,p);

            }
            printf("    -----------------------\n");
            while (fifo_out.isStillFull(p) == true)
            {
                printf("    BLOCKS TO DAW   : ");

                std::vector<float> output_data_of_current_channel = fifo_out.read(p);
                for (float sample : output_data_of_current_channel) {
                    std::cout << sample << " ";
                }
                std::cout << std::endl;
            }
            printf("\n");
        }
    }
    

    
    return 0;
}
