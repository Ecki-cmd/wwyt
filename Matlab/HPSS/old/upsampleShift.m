function out = upsampleShift(y,start_f,UP_NFFT)

[band_len,len_y] = size(y);
out = zeros(UP_NFFT,len_y);
out(start_f:start_f + band_len - 1,:) = y;

end