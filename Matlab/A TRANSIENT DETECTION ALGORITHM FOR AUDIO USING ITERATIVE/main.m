clear all;
close all;
clc;
[data,fs_old]=audioread('01-AchGottundHerr_4Kanal.wav');
gnd_truth = getGT_allInstrumentsBach('01-AchGottundHerr-GTNotes.mat',  '01-AchGottundHerr_4Kanal.wav');

%% seperate instruments
%get ground truths
violin_tru = gnd_truth(1);
klarinette_tru = gnd_truth(2);
sax_tru = gnd_truth(3);
fagott_tru = gnd_truth(4);

%generate real sound
violin = data(1:end,1);
klarinette = data(1:end,2);
sax = data(1:end,3);
fagott = data(1:end,4);

%generate virtual sounds
offset_vio = (violin_tru{1,1}.onsets + violin_tru{1,1}.duration)*fs_old;
violin_syn = synthesizeInstrument(violin_tru{1,1}.freq, ...
    violin_tru{1,1}.onsets*fs_old, offset_vio ,0.01*fs_old,fs_old);

offset_kla = (klarinette_tru{1,1}.onsets + klarinette_tru{1,1}.duration)*fs_old;
klarinette_syn = synthesizeInstrument(klarinette_tru{1,1}.freq, ...
    klarinette_tru{1,1}.onsets*fs_old, offset_kla ,0.01*fs_old,fs_old);

offset_sax = (sax_tru{1,1}.onsets + sax_tru{1,1}.duration)*fs_old;
sax_syn = synthesizeInstrument(sax_tru{1,1}.freq, ...
    sax_tru{1,1}.onsets*fs_old, offset_sax ,0.01*fs_old,fs_old);

offset_fag = (fagott_tru{1,1}.onsets + fagott_tru{1,1}.duration)*fs_old;
fagott_syn = synthesizeInstrument(fagott_tru{1,1}.freq, ...
    fagott_tru{1,1}.onsets*fs_old, offset_fag ,0.01*fs_old,fs_old);


virtual_inst{1} = violin_syn;
virtual_inst{2} = klarinette_syn;
virtual_inst{3} = sax_syn;
virtual_inst{4} = fagott_syn;


%listen to synth
%sound(lowpass(violin_syn,0.00001),fs); %offsets are very peaky! be aware, WARNING!!
%pause(28);
%sound(sax,fs);


%data vectors
instrument_vec = [violin, klarinette, sax, fagott];
tru_instr_vec = [violin_tru, klarinette_tru, sax_tru, fagott_tru];
instrument_names = ["Violin", "Clarinette", "Sax", "Basson"];
num_instr = 4;

%%
sig = fagott;

fs = 16000;
N = 0.04 * fs;
overlap = 0.03 * fs;
w = blackmanharris(640);

sig = resample(sig,fs,fs_old);
sig = sig / max(abs(sig));

%% buffer and fft
sig_buf = buffer(sig, N, overlap);
sig_win = sig_buf .* w;
sig_fft = fft(sig_win,N);
sig_fft = sig_fft(1:N/2,:);

% scaling was neglected

%% algorithmn

%% Parameters to chose
v = 3;
beta = 1.0;
tau = 10;
lambda_thr = 170;% sie schlagen vor: N/6;
delta = 0.09;
M = 20;

%% iterative part

% init
X = sig_fft'; % to be identical with the paper

% Loop
for n=1:M
    T_neg = abs(X) - abs([zeros(1,N/2); X(1:end-1,:)]);
    T_pos = abs(X) - abs([X(2:end,:); zeros(1,N/2)]);

    %macht das sinn dass die beiden jeweils nur geshifted sind?


    F = zeros(length(X),N/2);
    for j=v+1:N/2-v
        tmp_val = 0;
        for k=j-v:j+v
            tmp_val = tmp_val ...
                    + (1+ sign(T_neg(:,k))) .* T_neg(:,k) ...
                    + (1+ sign(T_pos(:,k))) .* T_pos(:,k);
        end
        F(:,j) = 0.5 * tmp_val;
    end



    % Step 1 Computing dynamic threshold
    lambda = zeros(length(X),N/2);

    for j=tau+1:N/2-tau
        tmp_val = 0;
        for k=j-tau:j+tau
            tmp_val = tmp_val + F(:,k);
        end
        lambda(:,j) = beta * tmp_val / (2*tau + 1);
    end

    gamma = sign(F - lambda - eps(0))*0.5 + 0.5;
    Sigma_gamma = sum(gamma');

    % Step 2 Extraction of the transient portion and update of X
    P = zeros(length(X),N/2);
    for j = 1:N/2
        if Sigma_gamma(j) >= lambda_thr
            P(:,j) = P(:,j) + delta * abs(X(:,j));
            X(:,j) = (1-delta) * abs(X(:,j));
        end
    end
    if n==1
        P1 = P;
    end
    if n ==5
        P5 = P;
    end
    if n==10
        P10 = P;
    end
end

%% Getting back the signal

% 5 percent rule
% energy_P = rms(P');
% energy_norm = energy_P / max(energy_P);
% energy_norm(energy_P <= 0.05) = 0;
% energy_norm(energy_norm > 0) = 1;
% energy_mx = repmat(energy_norm,N/2,1);

%P = energy_mx' .* P;
%use original phase
%P = P5;
trans_fft = P .* exp(1i .* angle(sig_fft'));
trans_fft = trans_fft';


[~,num_buf] = size(trans_fft);
out_buf_full = zeros(N,num_buf);
out_buf_full(1:N/2,:) = trans_fft;
out_buf_full(N/2+1,:) = trans_fft(1,:);
odd_sym_spec = flip(trans_fft);
out_buf_full(N/2+2:N,:) = conj(odd_sym_spec(1:end-1,:));
%out_buf_full = sig_fft1;
out_buf = ifft(out_buf_full,'symmetric');
sig2 = ibuffer(out_buf,N-overlap);

figure;
plot(sig);
hold on;
plot(sig2/max(sig2));
legend("signal", "transient signal");
title("Comparison between orignal signal and detected transient signal");

len = min([length(sig),length(sig2)]);

harm = sig(1:len)/sum(sig) - sig2(1:len)/(sum(sig2));
%sound(sig2*50,fs);