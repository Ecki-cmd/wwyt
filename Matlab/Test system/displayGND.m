function out = displayGND(gnd_onsets, fs)
% gnd_onsets: time of the onsets in sec
% fs: sampling rate
% if fs = 0, the gnd_onsets are already in samples
gnd_onsets = sort(gnd_onsets);

if fs ~= 0
    N = max(gnd_onsets);
    N_samples = ceil(N * fs);
    out = zeros(1,N_samples);
    gnd_onsets = round(gnd_onsets * fs);
    gnd_onsets(gnd_onsets == 0) = [];
    gnd_onsets = unique(gnd_onsets);
    out(gnd_onsets) = 1;
else
    % in case gnd_onsets are already given in samples
    if isinteger(gnd_onsets) == true
        out = zeros(1,max(gnd_onsets));
        gnd_onsets = unique(gnd_onsets);
        out(gnd_onsets) = 1;
    else
       disp("GND Truths must contain only integers (samples), if no fs is specified ");
    end
end

end