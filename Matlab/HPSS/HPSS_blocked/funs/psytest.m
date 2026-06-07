close all

% Psycho test spacec
time_ratio = 0.4;
frequ_ratio = 0.95;
ps_length = 40;
fft_length = 256;
Fs = 44100;
blocks = 10;

mask = [ones(fft_length/2,5) zeros(fft_length/2,5),ones(fft_length/2,10)];
% mask = zeros(fft_length/2,blocks);
mask(64,1) = 0;
mask(63,1) = 0;
mask(62,1) = 0;
mask(64,2) = 0;
mask(63,2) = 0;
mask(62,2) = 0;
% Create Pychomatrix
[pfmatrix,t0] = psychomat(time_ratio,frequ_ratio,ps_length,fft_length,Fs);

blocknew = zeros(fft_length/2,1*t0);

p_mask = ones(fft_length/2,50);
p_mask_psy = ones(fft_length/2,1);
 figure()
for ii = 1:blocks+50
%Do psycho filt
    p_mask = [p_mask(:,2:end) mask(:,ii)];
    p_mask_psy = [p_mask_psy psychofilt(p_mask,pfmatrix,0)];
    blocknew = sigbuff(mask(:,ii),blocknew,2);
    subplot(2,1,1)
    surf(p_mask_psy,"EdgeColor","none");
    subplot(2,1,2)
    imagesc(p_mask);

end
figure()
surf(p_mask_psy,"EdgeColor","none");
title('psychomask')
figure()
imagesc(p_mask_psy)
title('psychomask')
colorbar
figure()
imagesc(mask)
title('mask')
colorbar