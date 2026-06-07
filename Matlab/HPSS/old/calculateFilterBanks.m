function [out,start_f] = calculateFilterBanks(sig_fft,NFFT, M, OverlapFlag, fs, plotFlag)
% single block of sig_fft
% NFFT of single sided fft
FilterMatrix = MelFilterbankDesign(2*NFFT, M, OverlapFlag, fs, plotFlag);
FilterMatrix(FilterMatrix>0) = 1;
sig_bank = zeros(M,NFFT+1);

%start f of each band
start_f = zeros(1,M);

%irgendwann filterbänke hardcoden!
%aktuell variabel umzutesten
for bin = 1:NFFT + 1
    sig_bank(:,bin) = FilterMatrix(:,bin) * sig_fft(bin);
end
%dann spart man sich das hier:
out = cell(M,1);
%downsampling
for filt=1:M
    non_zeros = find(FilterMatrix(filt,:));
    out{filt} = sig_bank(filt,min(non_zeros):max(non_zeros));
    start_f(filt) = min(non_zeros);
end

%disp("warum ist letzter filter nach oben offen?");
if plotFlag == 1
    figure;
    hold on;
    
    ylabel("dB");
    xlabel("DFT bins");
   
    for i = 1:M
       tmp = abs(sig_bank(i,:));
       tmp = db(tmp);
       plot(tmp);
    end
    Filter_idx = 1:M;
    Filter_idx = string(Filter_idx);
    legend(Filter_idx);
end
