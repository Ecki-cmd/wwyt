function synth = synthesizeInstrument(freq_vec,onset_vec,offset_vec,hopsize,fs)

synth = freq_vec;
synth(isinf(synth)) = 0;
[m,n] = size(synth);
interp_time = 0: hopsize*n;
curr_time = 0 : hopsize : hopsize * n-1;
interp_freq = interp1(curr_time,synth,interp_time);
synth = 0.37 * cos(cumsum(interp_freq)*2*pi/fs);

synth = addSyntheticOffsets(synth,onset_vec,offset_vec);
synth = synth';
synth(isnan(synth)) = 0;

end
