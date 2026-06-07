% Harmonic/Percussive Separation
% based on Fitzgerald 2010

% depends on: CQT_Toolbox, utility


clear 
close all 
clc 

set(0, 'defaultaxesfontsize', 18)

addpath ../CQT_toolbox
addpath ../audio
addpath ../utility 

%% PARAMETERS 

% CQT ***************
fmin = 31.25; 
nr_octaves = 9; 
bins_per_octave = 36; 
fmax = fmin * 2^nr_octaves+1; 
gamma = (2.^(1/bins_per_octave) - 2.^(1/-bins_per_octave)) * 24.7/0.108; %or 0

%% Audio 

%[sig, fs]= audioread('../audio/sgt.wav');
[sig, fs]= audioread('../audio/intermediate_results/direct_drums_rhodes.wav');

%sig = mean(sig(70*fs:fs*80, :), 2); 
sig = sig(:, 1); 
%% CQT
fax = fmin*2.^(0:1/bins_per_octave:(nr_octaves));

Xcq1 = cqt(sig(:, 1), bins_per_octave, fs, fmin, fmax, 'gamma', gamma); 
%Xcq2 = cqt(sig(:, 2), bins_per_octave, fs, fmin, fmax, 'gamma', gamma); 

XF1 = Xcq1.c; 
%XF2 = Xcq2.c; 

if 1
    figure(1)
    subplot(211)
    imagesc(db(XF1))
    set(gca, 'Ydir', 'normal')
    set(gca, 'Ytick', 1:bins_per_octave:(nr_octaves*bins_per_octave+1))
    set(gca, 'Yticklabel', num2cell(fax(1:bins_per_octave:end)))
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Left ch. Constant Q Spectrogram 20*log(abs(X1))')
    subplot(212)
  %  imagesc(db(XF2))
    set(gca, 'Ydir', 'normal')
    set(gca, 'Ytick', 1:bins_per_octave:(nr_octaves*bins_per_octave+1))
    set(gca, 'Yticklabel', num2cell(fax(1:bins_per_octave:end)))
    xlabel('block (ind)')
    ylabel('Frequency (Hz)')
    title('Right ch. Constant Q Spectrogram 20*log(abs(X2))')

end

%% STFT

Xstft = stft(sig, 1024, 512); 

%Xstft = XF1; 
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


lh = 500; 
lp = 100; 

Xstft_abs = abs(Xstft); 

 for kk = 1:K
     
     for nn = 1:N
         
         if (nn-lh) > 0 && (nn+lh) < N
            Mh(kk, nn) = median(Xstft_abs(kk, (nn-lh):(nn+lh)));
         else
            Mh(kk, nn) = Xstft_abs(kk, nn); 
         end
     end
   
 end

lp_lower = lp; 
lp_upper = lp; 

for nn = 1:N
    
    for kk = 1:K
        
        if (kk-lp) > 0 && (kk+lp) < K
           Mp(kk, nn) = median(Xstft_abs((kk-lp):(kk+lp), nn));
        else 
           if  kk-lp < 0
               lp_lower = kk -1 ; 
               lp_upper = lp; 
           end
%            if  kk-lp > 0
%                lp_upper= -(kk - K);  
%            end              
           if  kk+lp > K
               lp_upper = 0; 
               lp_lower = lp; 
           end    
           
            Mp(kk, nn) = median(Xstft_abs((kk-lp_lower):(kk+lp_upper), nn));
     %       Mp(kk, nn) = Xstft_abs(kk, nn); 
        end    
    end
end
%% plotting re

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

%Xcq1.c = Mh.*exp(1i*angle(XF1)); 
%Xcq2.c = Mp.*exp(1i*angle(XF1)); 

%xharm = icqt(Xcq1); 
%xperc = icqt(Xcq2); 

Xharm = Xstft_abs.*Mh./(Mh+Mp);
Xperc = Xstft_abs.*Mp./(Mh+Mp);


xharm = istft(Xharm.*exp(1i*angle(Xstft)), 512); 
xperc= istft(Xperc.*exp(1i*angle(Xstft)), 512); 


%xperc= icqt(Mp.*exp(1i*angle(Xstft)), 512); 

multiplayer(sig, xharm, xperc, fs);

audiowrite('../audio/intermediate_results/per_drums_rhodes.wav', xperc, fs)



