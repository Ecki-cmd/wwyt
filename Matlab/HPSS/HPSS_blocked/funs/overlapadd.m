function [finalBlock] = overlapadd(Blocks,Channel_num, overlap)
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here
blocklen = size(Blocks,1);
finalBlock = zeros(blocklen,Channel_num);

% second half of first Block added
finalBlock(1:blocklen*overlap,:) = Blocks(blocklen*(1-overlap)+1:end,1:Channel_num);
% Second Block added
finalBlock = finalBlock + Blocks(:,Channel_num+1:2*Channel_num);
% first half of third Block added
finalBlock(blocklen*(1-overlap)+1:end,:) = finalBlock(blocklen*overlap+1:end,:) + Blocks(1:blocklen*overlap,2*Channel_num+1:end);
end

