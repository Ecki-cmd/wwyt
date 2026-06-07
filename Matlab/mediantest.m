clear
numSamples = 1024;
numBlocks = 18;
blocks = rand(numSamples,numBlocks);
old_value = blocks(:,1);
old_median = median(blocks);
new_median1 = old_median;
newVec = ones(numSamples,1);
blocksnew = appendAndRemove(blocks,newVec);
tic
for n = 1:numSamples
    new_median1(n,1) = median(blocks(n,:));
end
disp(toc*48000/numSamples)

function medianvector = medVec(old_value,new_value,old_median)
    medianvector = old_median;
    for n = 1:length(old_value)
        if new_value(n) <= old_median(n)
            % medianvector(n,1) = old_median(n);
        else
            if old_value(n) > old_median(n)
                % medianvector(n,1) = old_median(n);
            else
                
            end
        end
    end
end

function nextBlocks = appendAndRemove(block,newVec)
    nextBlocks = [block(:,2:end), newVec];
end