function buffered_signal = sigbuff2(signal, buff_sig, dim) %#codegen
    sz = size(buff_sig);
    % buffer_size = sz(dim) + numel(signal);
    buffered_signal = nan(sz);
    buffered_signal(1:numel(signal), :) = signal;
    buffered_signal = circshift(buffered_signal, -numel(signal), dim);
end
