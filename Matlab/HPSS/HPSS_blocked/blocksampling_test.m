clear; clc
blocks1 = rand(256,35);
blocks2 = blocks1;
magblocks = blocks1;
phaseblocks = blocks1;
blocknew = ones(256,1);
montecarlo = 10000000;
e1 = zeros(montecarlo,1);
e2 = zeros(montecarlo,1);

for n = 1:montecarlo
    s1 = tic;
    blocks1(:,1:end-1) = blocks1(:,2:end);
    blocks1(:,end) = blocknew;
    e1(n) = toc(s1);
    
    s2 = tic;
    blocks2 = cat(2,blocks2,blocknew);
    blocks2 = blocks2(:,2:end);
    e2(n) = toc(s2);
    
    true_test = blocks1 - blocks2;
    if mean(true_test,"all") ~= 0
        disp("Dat muss anders!")
        break
    end

    s3 = tic;
    magnew = abs(blocknew); phasenew = angle(blocknew); % get mag and phase
    blocks1 = cat(2,blocks1,blocknew);
    blocks1 = blocks1(:,2:end);
    magblocks = cat(2,magblocks,magnew); % append new block
    magblocks = magblocks(:,2:end); % shift to the left (delete oldest)
    phaseblocks = cat(2,phaseblocks,phasenew); % append new block
    phaseblocks = phaseblocks(:,2:end); % shift to the left (delete oldest)
    e3 = toc(s3);
    
    s4 = tic;
    blocks1 = cat(2,blocks1,blocknew);
    blocks1 = blocks1(:,2:end);
    magblocks = abs(blocks1);
    phaseblocks = angle(blocks1);
    e4 = toc(s4);
end

fprintf(['Methode 1a mean: %4.4f mys \n' ...
    'Methode 1b mean: %4.4f mys \n' ...
    'Methode 2a mean: %4.4f mys \n' ...
    'Methode 2b mean: %4.4f mys \n' ...
    ],1000000*mean(e1),1000000*mean(e2),...
    1000000*mean(e3),1000000*mean(e4))

