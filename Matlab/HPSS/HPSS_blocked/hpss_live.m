clear; close all; clc

% Get configuration from file
config_name = "config.txt";
config = get_config(config_name);

SignalType = "Radio";

switch SignalType
    case "dspIn"
        % Set up audio read from sound card input and setup audiowrite (playback)
        sig_in = audioDeviceReader("SamplesPerFrame",floor(config.fft_length*(1-config.overlap)));
        setup(sig_in)
        Fs = sig_in.SampleRate;
    case "Radio"
        adress = {'http://stream.eleden.com:8210/magic.aac';
        "http://uk1.internet-radio.com:8355";
        'http://www.radio.at/s/dnbradio';
        'http://soundcloud.com/stefan_raith/nachtschicht?ref=clipboard&p=i&c=1&si=62B50F91AC474A1FB8DB49AE2294866B'};
    
        sig_in = dsp.AudioFileReader(adress{2},"SamplesPerFrame",floor(config.fft_length*(1-config.overlap)));
        Fs = sig_in.SampleRate;
    case "wav"
        [File, wavdir] = uigetfile("*.wav");
        sig_in = dsp.AudioFileReader(strcat(wavdir,File),"SamplesPerFrame",floor(config.fft_length*(1-config.overlap)));
        Fs = sig_in.SampleRate;
    case "test_coder"
        wavdir = "C:\Users\Lucas Eckert\Desktop\Documenti\Graz\5. Semester\ADA\git_ADA\audio-datenanalysews23\Sound_files\WAV\";
        File = "Glenn-Miller-BigBand-short.wav";
        sig_in = dsp.AudioFileReader(strcat(wavdir,File),"SamplesPerFrame",floor(config.fft_length*(1-config.overlap)));
        Fs = sig_in.SampleRate;
end

[y_h, y_p] = hpss_blocked(sig_in,Fs,config_name,"playLengthInSeconds",1000);