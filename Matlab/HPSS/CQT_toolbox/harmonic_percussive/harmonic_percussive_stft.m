% Harmonic/Percussive Separation
% based on Fitzgerald 2010

% depends on: utility
% revision: July 3



clear 
close all 
clc 

set(0, 'defaultaxesfontsize', 18)

addpath ../audio
addpath ../utility 

%% PARAMETERS 

%% Audio 

[sig, fs]= audioread('../audio/intermediate_results/direct_drums_rhodes.wav');
sig = sig(:, 2); 

%% STFT

Xstft = stft(sig, 1024, 512); 

XF1 = Xstft; 

if 1
    figure(1)
    imagesc(db(Xstft))
    set(gca, 'Ydir', 'normal')
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Left ch. STFT 20*log(abs(X1))')
end

%% Median filtering 

N = size(Xstft,2);
K = size(Xstft,1); 

Mh = zeros(size(Xstft)); 
Mp = zeros(size(Xstft)); 


lh = 10; 
lp = 80; 

Xstft_abs = abs(Xstft); 

for kk = 1:K
    for nn = 1:N
        
        lh_lower = lh;
        lh_upper = lh;
        
        if  nn-lh <= 0
            lh_lower= nn - 1;
        end
        if  nn+lh > N
            lh_upper = N - nn;
        end
        
        Mh(kk, nn) = median(Xstft_abs(kk, (nn-lh_lower):(nn+lh_upper)));
    end
end

for nn = 1:N
    for kk = 1:K
        
        lp_lower = lp;
        lp_upper = lp;
        
        if  kk-lp <= 0
            lp_lower = kk -1 ;
        end
        if  kk+lp > K
            lp_upper = K -kk;
        end
        Mp(kk, nn) = median(Xstft_abs((kk-lp_lower):(kk+lp_upper), nn));
    end
end

%% Plotting results

if 1
    figure(3)
    subplot(3, 1, 1)
    imagesc(db(Xstft))
    set(gca, 'Ydir', 'normal')
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Spectrogram')
     subplot(3, 1, 2)
    imagesc(db(Mh))
    set(gca, 'Ydir', 'normal')
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Harmonic Mask')
     subplot(3, 1, 3)
    imagesc(db(Mp))
    set(gca, 'Ydir', 'normal')
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Percusive Mask')
end

%% Resynthesis

%Xharm = Xstft_abs.*Mh./(Mh+Mp); 
%Xperc = Xstft_abs.*Mp./(Mh+Mp);

Xharm = Xstft_abs.*Mh/max(max(Mh)); % only apply mask
Xperc = Xstft_abs.*Mp/max(max(Mp));

xharm = istft(Xharm.*exp(1i*angle(Xstft)), 512); 
xperc= istft(Xperc.*exp(1i*angle(Xstft)), 512); 

multiplayer(sig, xharm, xperc,  fs);

audiowrite('../audio/intermediate_results/per_drums_rhodes.wav', xperc, fs)
audiowrite('../audio/intermediate_results/harm_drums_rhodes.wav', xharm, fs)



