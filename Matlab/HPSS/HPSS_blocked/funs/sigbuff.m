function buffered_signal = sigbuff(signal, buff_sig, dim)
    % SIGBUFF This function creates a matrix or vector which adds the
    % newest entry to the buffer, and deletes the oldest one

    sz = size(buff_sig);
    
    if dim == 1
        buffered_signal = cat(1, buff_sig, signal);
        comp_mat = ones(sz);
        nan_mat = nan(size(signal));
        comp_mat = cat(1, nan_mat, comp_mat);
    elseif dim == 2
        buffered_signal = cat(2, buff_sig, signal);
        comp_mat = ones(sz);
        nan_mat = nan(size(signal));
        comp_mat = cat(2, nan_mat, comp_mat);
    elseif dim == 3
        buffered_signal = cat(3, buff_sig, signal);
        comp_mat = ones(sz);
        nan_mat = nan(size(signal));
        comp_mat = cat(3, nan_mat, comp_mat);
    else
        error('Unsupported dimension for concatenation.');
    end
    
    buffered_signal = buffered_signal .* comp_mat;
    buffered_signal(isnan(buffered_signal)) = [];
    buffered_signal = reshape(buffered_signal, sz);
end

% function buffered_signal = sigbuff(signal,buff_sig,dim)
%     % SIGBUFF This function creates a matrix or vector which adds the
%     % newest entry to the buffer, and deletes the oldest one
% 
%     sz = size(buff_sig);
%     buffered_signal = cat(dim,buff_sig,signal);
%     comp_mat = ones(sz); nan_mat = nan(size(signal));
%     comp_mat = cat(dim,nan_mat,comp_mat);
%     buffered_signal = buffered_signal.*comp_mat;
%     buffered_signal(isnan(buffered_signal)) = [];
%     buffered_signal = reshape(buffered_signal,sz);
% end