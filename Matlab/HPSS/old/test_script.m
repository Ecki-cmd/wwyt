

clear all;
close all;
clc;


% Signal 
% [FileName,PathName] = uigetfile("*.wav","Select Wav File");
% wavpath = PathName + "" + FileName;
% [signal,fs]=audioread(wavpath);
% signal = sum(signal,2)/size(signal,2);
fs = 44100;
duration = 2;
time_vec = linspace(0,duration,duration*fs);
signal_sanity = sin(2*pi*1000*time_vec*fs);
signal_sanity = signal_sanity;% + sin(2*pi*7*time_vec*fs);
signal = signal_sanity;

signal = wgn(1,10000000,0,1);
%% buffer and fft
N=256 * 2;
overlap = N / 2;
win_func = hann(N+1);
win_func = win_func(1:N);
sig_buf = buffer(signal, N, overlap);
sig_win = sig_buf .* win_func;
sig_fft2 = fft(sig_win,N);
sig_fft = sig_fft2(1:N/2+1,:);

y=sig_fft;

    

%% Getting back the signal
    
    %trans_fft = abs(sig_fft) .* exp(1i .* angle(sig_fft)); %was nimm ich da für phase
    trans_fft = sig_fft;
    
    
    [~,num_buf] = size(trans_fft);
    out_buf_full = zeros(N,num_buf);
    out_buf_full(1:N/2,:) = trans_fft(1:N/2,:);
    out_buf_full(N/2+1,:) = trans_fft(1,:);
    odd_sym_spec = flip(trans_fft);
    out_buf_full(N/2+1:N,:) = conj(odd_sym_spec(1:end-1,:));
    %out_buf_full = sig_fft1;
    out_buf = ifft(out_buf_full,'symmetric');
    sig2 = ibuffer(out_buf,N-overlap);