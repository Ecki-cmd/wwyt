%hpss nach vorlage https://www.mathworks.com/help/audio/ug/time-frequency-masking-for-harmonic-percussive-source-separation.html
% TODO: Onset maske filtern (averaging)


clear all;
close all;
clc;


% Signal 
[FileName,PathName] = uigetfile("*.wav","Select Wav File");
wavpath = PathName + "" + FileName;
[signal,fs]=audioread(wavpath);
signal = sum(signal,2)/size(signal,2);


%% Parameter
%HPSS 
Contribution_threshold = 0.5;
%HFC Onset
Onset_reduction = 0.9;

%auto-Scale HFC Detection choose 1 or 0 
scale = 1; 

%For mask..
psycho = 1;

%multiband
use_multiband = 0;
band_selector = 2;
N_filt = 6;

%Write Files
Create_wav = 0;

%Plots
plotFlag = 0;
test_mode = 0;
gnd_truth = 0;
%smooth onset functions
smoothen = 1;

%sanity tests
do_sanity_check = 0;
use_sine_as_sig = 0;
%% Play sound:
harmonics = 0;
transients = 0;

%% Signal

% window_length = 256;
% 
% %HPSS using binary Mask
% win = hann(window_length,"periodic");
% overlapLength = floor(numel(win)/2);
% fftLength = 2^nextpow2(numel(win) + 1);
% 
% if use_sine_as_sig == 1
%     duration = 2;
%     time_vec = linspace(0,duration,duration*fs);
%     signal_sanity = sin(2*pi*1*time_vec*fs);
%     signal_sanity = signal_sanity + sin(2*pi*7*time_vec*fs);
%     signal = signal_sanity;
% end

% eigentlich haben wir hier overlap von N/4, weil stft ja einseitig arbeitet
% außerdem geben wir der stft ein window mit 256 samples, wie kann man dann
% ein einseitiges spektrum von 256 haben???
%aber irgendwie geht es sich aus.... weil der sinus stimmt ja (y_sanity)
% y = stft(signal,Window=win,OverlapLength=overlapLength,FFTLength=fftLength,FrequencyRange="onesided");
% if use_sine_as_sig == 1
%     y_sanity = y;
% end

%% buffer and fft
N=256 * 2;
overlap = N / 2;
win = hann(N+1);
win = win(1:N);
sig_buf = buffer(signal, N, overlap);
sig_win = sig_buf .* win;
sig_fft2 = fft(sig_win,N);
sig_fft = sig_fft2(1:N/2+1,:);

% if do_sanity_check == 1
%     subplot(2,1,1)
%     imagesc(db(y));
%     title("Both input spectra (they should be of same length in theory??)");
%     xlabel("matlab stft");
%     subplot(2,1,2)
%     imagesc(db(sig_fft));
%     xlabel("handwritten stft");
% end
y=sig_fft;


%--------------MULTIBAND

%sig_fft = cell(N_filt,1);
%hab die filterbank function schon für einen block gschrieben darum das
%hier
%----------das spart man sich eigentlich
% correction_cell = cell(N_filt,length(y));
% for i= 1:length(y)
%     [correction_cell(:,i),start_f] = calculateFilterBanks(y(:,i),window_length, N_filt, 1, fs, 0);
% end
% for band=1:N_filt
%     band_mx_tmp = cell2mat(correction_cell(band,:));
%     
%     %get correct dimensions for reshaping
%     band_length = length(correction_cell{band,1});
%     tmp = reshape(band_mx_tmp,band_length,length(y));
%     sig_filt{band} = tmp;
% end
%----------
%--------------

%run code on single band for testing
% if use_multiband == 1
%     y = sig_filt{band_selector};
%     tmp_start_f = start_f(band_selector);
%     UP_NFFT = fftLength/2+1;
%     [new_len,~] = size(y);
%     window_length = new_len - 1;
% end

ymag = abs(y);
yphi = angle(y);
y_pow = sum(ymag.^2)/(size(ymag,1));

%  figure
% plot(y_pow)
% title('energie in block')

%% HPSS Spectrum Enhancing
timeFilterLength = 0.2;
timeFilterLengthInSamples = timeFilterLength/((numel(win) - overlap)/fs);
ymagharm = movmedian(ymag,timeFilterLengthInSamples,2);

if plotFlag == 1
    figure()
    imagesc(log10(ymagharm.^2))
    title("Harmonic Enhanced Audio")
    view([0,90])
    axis tight
end
% Spectogram Percussive Enhanced
frequencyFilterLength = 500;
frequencyFilterLengthInSamples = frequencyFilterLength/(fs/N);
ymagperc = movmedian(ymag,frequencyFilterLengthInSamples,1);
if plotFlag == 1
    figure()
    imagesc(log10(ymagperc.^2))
    title("Percussive Enhanced Audio")
    view([0,90])
    axis tight
end

%% HFC  onset by hand and onset reduction for Mask
%     % for ii =1:size(ymag,2)
%     %     HFC(ii) = sum((abs(ymag(:,ii)).^2).*k')/window_length;
%     % end
%     k = 1:floor(N/2)+1;
%     HFC = zeros(size(ymagperc,2),1);
%     for ii = 2:length(HFC)
%         for jj = 1:floor(N/2)+1
%             temp = (ymag(jj,ii)-ymag(jj,ii-1))*k(jj);
%             temp = ((temp+abs(temp))/2)^2;
%             HFC(ii)=HFC(ii)+temp;
%         end
%         HFC(ii)=HFC(ii)/floor(N/2);
%         HFC(ii) = HFC(ii)/100;      % Erfahrungswert für skalierung
%     end
%     if plotFlag == 1
%         figure();
%         subplot(2,1,1)
%         plot(HFC)
%     end
%     
%     HFC_scaled = zeros(size(HFC));
%     for ii = 1:length(y_pow)
%         if y_pow(ii) > 0.01
%             HFC_scaled(ii) = HFC(ii)/y_pow(ii);
%         end
%     end
%     if plotFlag == 1
%         subplot(2,1,2)
%         plot(HFC_scaled)
%         title('HFC scaled')
%     end
%     
%     %Limiter
%     HFC_scaled(HFC_scaled>1) = 1;
%     HFC(HFC>1) = 1;
%     
%     %Averaging the HFC depending on how many blocks are stored?
%     num_of_blocks = 2;
%     for ii=num_of_blocks:length(HFC_scaled)
%         HFC_scaled(ii) = mean(HFC_scaled(ii-(num_of_blocks-1):ii));
%     end
%     
%     if plotFlag == 1
%         figure();
%         plot(HFC_scaled)
%         title('HFC scaled - avg (depending on how many blocks are saved (now 2))')
%     end  

%% Make both Masks..
% total magnidute per pin
totalMagnitudePerBin = ymagharm + ymagperc;

%Create Mask
harmonicMask = ymagharm > (totalMagnitudePerBin*Contribution_threshold);
percussiveMask = ymagperc > (totalMagnitudePerBin*Contribution_threshold);
MaskMask = ones(size(percussiveMask));



%% Upsample MaskMask & percussive mask

% if use_multiband == 1
%     out = upsampleShift(MaskMask,tmp_start_f,UP_NFFT);
%     MaskMask = out;
% end
% 
% if use_multiband == 1
%     out = upsampleShift(percussiveMask,tmp_start_f,UP_NFFT);
%     percussiveMask = out;
% end

%% Phase Method
% lower_f = 1;

% upper_f = N/2; %50 is ganz gut
% 
% yphi_shift_1 = [ zeros(upper_f-lower_f+1,1) yphi(lower_f:upper_f,1:end-1)];
% yphi_shift_2 = [ zeros(upper_f-lower_f+1,2) yphi(lower_f:upper_f,1:end-2)];
% d_phi = princarg(yphi(lower_f:upper_f,:) - 2*yphi_shift_1 + yphi_shift_2);
% nu_phi = 2/size(yphi_shift_1,1) * sum(abs(d_phi),1);
% if plotFlag == 1
%     figure()
%     title("Phase difference Spectrum of original signal STFT until upper_F");
%     imagesc(d_phi(lower_f:upper_f,:) );
% end
% %% Complex method
% ymag_shift_1 = [zeros(upper_f-lower_f+1,1) ymag(lower_f:upper_f,1:end-1)];
% gamma = sqrt(ymag_shift_1 .^ 2 + ymag(lower_f:upper_f,1:end) .^ 2 - ...
%     ymag(lower_f:upper_f,1:end) .* ymag_shift_1 .* cos(d_phi));
% nu_c = 2/size(ymag_shift_1,1) * sum(gamma,1);
%     
%     
%     
%     %% 2D Bello Phase-Energy
% %     ymag_shift_1 = [zeros(N/2+1,1), ymag(1:end,1:end-1)];
% %     delta_E = ymag - ymag_shift_1;
% %     
% %     lower_f = 1;
% %     upper_f = N/2 + 1;
% %     yphi_shift_1_2d = [ zeros(upper_f-lower_f+1,1) yphi(lower_f:upper_f,1:end-1)];
% %     yphi_shift_2_2d = [ zeros(upper_f-lower_f+1,2) yphi(lower_f:upper_f,1:end-2)];
% %     d_phi_2d = princarg(yphi(lower_f:upper_f,:) - 2*yphi_shift_1_2d + yphi_shift_2_2d);
% %     
% %     [n,m] = size(d_phi_2d);
% %     
% %     
% %     mean_phi = mean(abs(delta_E));
% %     mean_energy = mean(abs(d_phi_2d));
% %     mean_t = mean_phi .* mean_energy;
% %     
% %     
% %     if plotFlag == 1
% %         %display histogram data at time k
% %         k = 800;
% %        
% %         hist_data = zeros(n,m,2);
% %         hist_data(:,:,1) = delta_E;
% %         hist_data(:,:,2) = d_phi_2d;
% %         tmp_hist = hist_data(:,k,:);
% %         tmp_hist = reshape(tmp_hist,n,2);
% %         figure;
% %         scatter(tmp_hist(:,1),tmp_hist(:,2));
% %         xlabel("energie");
% %         ylabel("phase");
% %     end
%     
%     %% Comparision of Onset Methods 
%     
%     
% %     if test_mode == 1
% %         %get GND Truths
% %         
% %         gnd_onsets = test_single_file();
% %         gnd_plot = displayGND(gnd_onsets, fs / fftLength*2);
% %         nu_c_ = zscore(nu_c);
% %         nu_phi_ = zscore(nu_phi);
% %         mean_t_ = zscore(mean_t);
% %         HFC_ = zscore(HFC');
% %         
% %        
% %         
% %         if smoothen == 1
% %             [b,a] = butter(13,0.1);
% %             nu_c_ = filtfilt(b,a,nu_c_);
% %             nu_phi_ = filtfilt(b,a,nu_phi_);
% %             mean_t_ = filtfilt(b,a,mean_t_);
% %             HFC_ = filtfilt(b,a,HFC_);
% %             
% %         end
% %         
% %         max_val = max([nu_c_,nu_phi_,mean_t_,HFC_]);
% %         figure()
% %         hold on;
% %         plot(nu_phi_);
% %         plot(nu_c_);   
% %         plot(mean_t_)
% %         plot(HFC_);
% %         plot(gnd_plot*max_val,"LineWidth",2);
% %         legend("phase","complex","2d Bello","HFC","GND");
% %         
% %         figure()
% %         subplot(4,1,1);
% %         title("Complex method")
% %         hold on;
% %         plot(nu_c_);
% %         plot(gnd_plot*max(nu_c_));
% %         
% %         subplot(4,1,2);
% %         hold on;
% %         title("2D Bello")
% %         plot(mean_t_);
% %         plot(gnd_plot*max(mean_t_));
% %         
% %         subplot(4,1,3);
% %         hold on;
% %         title("Phase method")
% %         plot(nu_phi_);
% %         plot(gnd_plot*max(nu_phi_));
% %         
% %         subplot(4,1,4);
% %         hold on;
% %         title("HFC")
% %         plot(HFC_);
% %         plot(gnd_plot*max(HFC_));
% %         sgtitle("NO Band")
% %         saveas(gcf,"NO Band.png")
% %         %sgtitle("Band: "+bandcnt)
% %         %saveas(gcf,"Band "+bandcnt+".png")
% %     end
%     
%     
% %% Phase and Complex ODF
% 
% 
% if gnd_truth
%     gnd_onsets = test_single_file();
%     gnd_plot = displayGND(gnd_onsets, fs / N*2);
% end
% figure()
% subplot(4,1,1);
% title("Complex method")
% hold on;
% plot(nu_c);
% if gnd_truth
%     plot(gnd_plot*max(nu_c));
% end
% subplot(4,1,2);
% hold on;
% title("Phase method")
% plot(nu_phi);
% if gnd_truth
%     plot(gnd_plot*max(nu_phi));
% end
% % ODF Product
% odf = zeros(length(nu_phi),1);
% old_storage = 5;
% odf_temp = ones(5,1);
% for ii = 2:length(nu_phi)
%     odf(ii)=(odf(ii-1)+nu_phi(ii)*nu_c(ii)/mean(odf_temp))/2;
%     if odf(ii)<1
%         odf(ii)=1;
%     end
%     if odf(ii)>2
%         odf(ii)=2;
%     end    
%     odf_temp(mod(ii-1,old_storage)+1) = nu_phi(ii)*nu_c(ii); 
%     if odf_temp(mod(ii-1,old_storage)+1)==0
%     odf_temp(mod(ii-1,old_storage)+1)=1;
%     end
% end
% odf(1:5)=1; % dont plot einschwingvorgang

odf_old = ones(5,1);
odf = zeros(size(ymag,2),1);
nu_c= odf;
nu_phi = odf;

for ii = 36:length(odf)
    [odf(ii),odf_old,nu_c(ii),nu_phi(ii)] = comphaseodf(yphi(:,ii-35:ii),ymag(:,ii-35:ii),odf_old,odf(ii-1),N);
end

figure()
subplot(4,1,1);
title("Complex method")
hold on;
plot(nu_c);
if gnd_truth
    plot(gnd_plot*max(nu_c));
end
subplot(4,1,2);
hold on;
title("Phase method")
plot(nu_phi);
if gnd_truth
    plot(gnd_plot*max(nu_phi));
end
subplot(4,1,3);
hold on;
title("ODF produkt")
plot(odf-1);
if gnd_truth
    plot(gnd_plot*max(odf));
end

subplot(4,1,4);
hold on;
title("Signal Energy")
plot(y_pow);
if gnd_truth
    plot(gnd_plot*max(y_pow));
end

%% Sensitivity
odf = tanh(odf - 1);
%%
figure;
alpha = -100
subplot(4,1,1);
odf1 = sensitivity(odf,alpha);


plot(odf1);
ylim([0,1])
legend(string(alpha))

alpha=-0.5
subplot(4,1,2);
odf1 = sensitivity(odf,alpha);
plot(odf1);
legend(string(alpha))
ylim([0,1])


alpha= 0.5
subplot(4,1,3);
odf1 = sensitivity(odf,alpha);
plot(odf1);
legend(string(alpha))
ylim([0,1])


alpha = 100;
subplot(4,1,4);
odf1 = sensitivity(odf,alpha);
plot(odf1);
legend(string(alpha))
ylim([0,1])

%% Add ODF to masks

for ii = 1:length(odf)
    MaskMask(:,ii)=MaskMask(:,ii)*(odf(ii)-1)*Onset_reduction;
end

MaskHarm = (1-MaskMask.*percussiveMask);
MaskPerc = MaskMask.*percussiveMask;

% Limits mask between 0...1
MaskHarm(MaskHarm>1) = 1;
MaskHarm = max(MaskHarm,0);

MaskPerc(MaskPerc>1) = 1;
MaskPerc = max(MaskPerc,0);


if plotFlag == 1
    figure()
    subplot(2,1,1)
    imagesc(percussiveMask)
    colorbar
    title("Percussive Mask HPSS")
    subplot(2,1,2)
    imagesc(MaskPerc)
    colorbar
    title("Mask Overlay HPSS and HFC Transient detection - extract Transients")

    figure()
    subplot(2,1,1)
    imagesc(harmonicMask)
    colorbar
    title("Harmonic Mask HPSS")
    subplot(2,1,2)
    imagesc(MaskHarm)
    colorbar
    title("Mask Overlay HPSS and HFC Transient detection - extract harmonics")
end


% Add psychoacoustic considerations
if psycho
    ps_length = 10;
    time_ratio = 0.2;
    frequ_ratio = 0.95;
    [pfmatrix,t0] = pf(time_ratio,frequ_ratio,ps_length,N/2);
    Elon_mask1 = zeros(size(MaskPerc));
    for ii = 36:size(MaskHarm,2)
        Elon_mask1(:,ii)=psychofilt(MaskPerc(:,ii-35:ii),pfmatrix,t0);
    end
% 
%     % Plot example how this filter looks
%     if plotFlag == 1
%         figure()
%         surf(pfmatrix(:,:,22)+pfmatrix(:,:,50)+pfmatrix(:,:,100)+pfmatrix(:,:,+200),"EdgeColor","none");
%         figure()
%         surf(sum(pfmatrix,3),"EdgeColor","none");
%     end
%     Elon_mask1 = zeros(size(MaskPerc));
%     %Elon_mask2 = zeros(size(MaskHarm));
% 
%     for ii = 1:size(MaskPerc,2)-(ps_length)
%         Elon1 = zeros(size(pfmatrix(:,:,1)));
%         %Elon2 = ones(size(pfmatrix(:,:,1)));
%         for jj = 1:size(MaskPerc,1)-1           
%             Elon1 = max(Elon1,pfmatrix(:,:,jj).*MaskPerc(jj,ii));
%             %Elon2 = max(Elon2,pfmatrix(:,:,jj).*MaskHarm(jj,ii));
%             %Elon = Elon + pfmatrix(:,:,jj).*MaskPerc(jj,ii);
% %             if ii > ps_length-t0+1
% %                 Elon_mask(jj,ii) = sum(sum(flip(pfmatrix(:,:,jj),2).*MaskPerc(jj,ii-ps_length+t0:ii+t0-1)));
% %             end
%         end
%        if ii > t0 % Postion in pfMatrix of true value
%             Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0),Elon1);
%             %Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0),Elon2);
%             %Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0) = Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0)+Elon;
%        end
%     end
    MaskPerc = Elon_mask1;

    figure
    imagesc(MaskPerc);

    figure
    imagesc(ymag);
    MaskHarm = 1-Elon_mask1;
    
%  if plotFlag == 1
%         figure
%         surf(MaskPerc(:,190:220),"EdgeColor","none");
%         title('perc')
%         colorbar
%         figure
%         surf(MaskHarm(:,190:220),"EdgeColor","none");
%         title('harm')   
%             figure
%             imagesc(Elon_mask);
%             title('Elon Mask')
%         colorbar
%    end
%     figure
%     imagesc(MaskHarm);
%     title('Elon Mask')
%     colorbar
end


%% Upsample
% if use_multiband == 1
%     out = upsampleShift(y,tmp_start_f,UP_NFFT);
%     y = out;
% end

%% Apply Mask
yharm = MaskHarm.*y;
yperc = MaskPerc.*y;


if plotFlag == 1
    figure()
    subplot(3,1,1)
    imagesc(abs(yharm))
    title('Harmonic Spectrum')
    subplot(3,1,2)
    imagesc(ymag)
    title('Original Spectrum')
    subplot(3,1,3)
    imagesc(abs(yperc))
    title('Percussive Spectrum')
end

%Inverse Transform

%yperc = y_sanity;

h = istft(yharm,Window=win,OverlapLength=overlap, ...
    FFTLength=N,ConjugateSymmetric=true,FrequencyRange="onesided");

p = istft(yperc,Window=win,OverlapLength=overlap, ...
    FFTLength=N,ConjugateSymmetric=true,FrequencyRange="onesided");

% %% Getting back the signal
% 
% %trans_fft = abs(sig_fft) .* exp(1i .* angle(sig_fft)); %was nimm ich da für phase
% trans_fft = sig_fft;
% 
% [~,num_buf] = size(trans_fft);
% out_buf_full = zeros(N,num_buf);
% out_buf_full(1:N/2,:) = trans_fft(1:N/2,:);
% out_buf_full(N/2+1,:) = trans_fft(N/2+1,:);
% odd_sym_spec = flip(trans_fft);
% out_buf_full(N/2+1:N,:) = conj(odd_sym_spec(1:end-1,:));
% %out_buf_full = sig_fft1;
% out_buf = ifft(out_buf_full,'symmetric');
% sig2 = ibuffer(out_buf,N-overlap);
% if do_sanity_check == 1
%     figure()
%     plot(sig2);
%     hold on;
%     plot(signal);
%     legend("restored sig","original signal");
%     title("compare sig to ift(fft(sig))");
% end
% %% Getting back the signal
% %% Copy paste for harm
% %trans_fft = abs(sig_fft) .* exp(1i .* angle(sig_fft)); %was nimm ich da für phase
% trans_fft = yharm;
% 
% [~,num_buf] = size(trans_fft);
% out_buf_full = zeros(N,num_buf);
% out_buf_full(1:N/2,:) = trans_fft(1:N/2,:);
% out_buf_full(N/2+1,:) = trans_fft(N/2+1,:);
% odd_sym_spec = flip(trans_fft);
% out_buf_full(N/2+1:N,:) = conj(odd_sym_spec(1:end-1,:));
% %out_buf_full = sig_fft1;
% out_buf = ifft(out_buf_full,'symmetric');
% h_1 = ibuffer(out_buf,N-overlap);
% if do_sanity_check == 1
%         figure()
%         plot(h_1);
%         hold on;
%         plot(h);
%         legend("matlab istft","handwritten istft");
%         title("compare the two istfts for harm");
% end
% %% Getting back the signal
% %% Copy paste for perc
% 
% trans_fft = yperc;
% 
% [~,num_buf] = size(trans_fft);
% out_buf_full = zeros(N,num_buf);
% out_buf_full(1:N/2,:) = trans_fft(1:N/2,:);
% out_buf_full(N/2+1,:) = trans_fft(N/2+1,:);
% odd_sym_spec = flip(trans_fft);
% out_buf_full(N/2+1:N,:) = conj(odd_sym_spec(1:end-1,:));
% %out_buf_full = sig_fft1;
% out_buf = ifft(out_buf_full,'symmetric');
% p_1 = ibuffer(out_buf,N-overlap);
% if do_sanity_check == 1
%     figure()
%     plot(p_1);
%     hold on;
%     plot(p);
%     legend("matlab istft","handwritten istft");
%     title("compare the two istfts for perc");
% end

%% Choose Signal
%play percussive part
if transients
sound(p,fs);
end

%play hamonic part
if harmonics
sound(h,fs);
end
%play source signal
%sound(signal,fs);

%Create Wavs
if Create_wav
    audiowrite(FileName(1:end-4)+"_Transient.wav",p,fs);
    audiowrite(FileName(1:end-4)+"_harmonic.wav",h,fs);
    audiowrite(FileName(1:end-4)+"_original.wav",signal,fs);
end

%% Functions

function [psycho_filt,t0] = pf(ratio_time,ratio_frequency,duration,windowlength)
    %Create a Psychoacoustic filter Matrix for Spectralmask in time and freq
    %Frequency span is 1 quinte
    %ratio_frequency :  where filter starts in % from frequency pin
    %ratio_time:        how many % of duration is attack
    %duration :         how long this filter lasts in Blocks

    psycho_filt = zeros(windowlength,duration,windowlength);

    for k = 1:windowlength
        duration_k = round(duration*exp(-k/(windowlength/5)));
        tau1 = round(duration*ratio_time);
        tau2(k) = round(duration_k*(1-ratio_time));
        if tau2(k)<1
            tau2(k)=1;
        end
        upper = 3*round(ratio_frequency*k)/2;   %Quinte
        tau3 = round(k-round(ratio_frequency*k));
        tau4 = round(upper-k);
        if upper > windowlength
            upper = windowlength;
        end
        fpoints = round(ratio_frequency*k):upper;



        
        
        for ii = fpoints(1):fpoints(end)
            for jj = 1:duration
                %Time attack/Release
                if jj < tau1
                    psycho_filt(ii,jj,k) = (1-exp(-jj/(tau1/5)));
                else
                    psycho_filt(ii,jj,k) = exp(-(jj-tau1)/(tau2(k)/0.5));
                end
                %Frequency attack/Release
                if ii < k
                    psycho_filt(ii,jj,k) = psycho_filt(ii,jj,k)*(1-exp(-(ii-fpoints(1))/(tau3/5)));
                else
                    psycho_filt(ii,jj,k) = psycho_filt(ii,jj,k)*exp(-((ii-k))/(tau4/5));
                end
            end
        end
        %psycho_filt(:,:,k)=psycho_filt(:,:,k)./sum(sum(psycho_filt(:,:,k)));
    end
    t0 = tau1;

end


function psybloc = psychofilt(blockMask,psymat,t0)
% blockMask     mask matrix of current saved HPSS blocks - odf scaled
% psymat        psychomatrix generated in function psychomat   
    
    b_len = length(blockMask);
    %hist_len = size(blockMask,2);
    mat_len = size(psymat,2);
    %psyblocmat = zeros(size(blockMask));
    psybloc= zeros(b_len,1);
    
    for ii = 1:b_len-1
        p_temp = 0;
        for jj = t0:mat_len           
            for kk =1:b_len-1
                p_temp1 = psymat(kk,jj,ii)*blockMask(kk,end-jj+t0);
                if p_temp1 >p_temp
                    p_temp = p_temp1;
                end

               % p_temp1 = max(Elon1,psymat(:,:,jj).*MaskPerc(jj,ii));
        %Elon2 = max(Elon2,pfmatrix(:,:,jj).*MaskHarm(jj,ii));
        %Elon = Elon + pfmatrix(:,:,jj).*MaskPerc(jj,ii);
%             if ii > ps_length-t0+1
%                 Elon_mask(jj,ii) = sum(sum(flip(pfmatrix(:,:,jj),2).*MaskPerc(jj,ii-ps_length+t0:ii+t0-1)));
             end
        end
        psybloc(ii) = p_temp;
    end
%    if ii > t0 % Postion in pfMatrix of true value
%         Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0),Elon1);
%         %Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0),Elon2);
%         %Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0) = Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0)+Elon;
%    end
end
