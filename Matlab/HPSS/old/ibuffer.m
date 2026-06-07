function res = ibuffer(sig, hopsize)
    [N,num_buf] = size(sig);
    res = zeros(hopsize*(num_buf-1) + N,1);
for block=1:num_buf
   res( (block-1)*hopsize + 1: (block-1)*hopsize + N) = ...
   res( (block-1)*hopsize + 1: (block-1)*hopsize + N) + sig(:,block);
end

