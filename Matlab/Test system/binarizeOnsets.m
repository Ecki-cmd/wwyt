function out = binarizeOnsets(sig,threshold, fs,win_len)
%signal of onset detection
%threshold above something is counted as onset
% if fs = 0, the gnd_onsets are already in samples

[~, locs] = pkpicker(sig,threshold);
if fs == 0
    out = locs;
else
   out = locs/ fs * win_len / 2; 
end