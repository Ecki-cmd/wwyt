clear; close all; clc

% get configuration from file
config = get_config("config.txt");

adress = {'http://stream.eleden.com:8210/magic.aac';
    'http://uk1.internet-radio.com:8355';
    'https://www.radio.at/s/dnbradio'};

astream = dsp.AudioFileReader(adress{2},"SamplesPerFrame",config.window_length);
aplayback = audioDeviceWriter(astream.SampleRate);

for i = 1:10000
    audio = astream();
    aplayback(audio);
end
