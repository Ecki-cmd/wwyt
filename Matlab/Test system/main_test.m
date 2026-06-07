%2023 Jonathan Wögerbauer
clc,close all,clear all;

addpath("Matlab Midi Toolbox")
addpath("NewGuy012-spider_plot-20.4.0.0")

midi_folder = uigetdir("title","Select folder for MIDI");
wav_folder = uigetdir("title","Select folder for WAV");
[FileName,PathName] = uigetfile("*.xlsx","Select folder for XLSX");
xlsx_path = PathName + "" + FileName;

%%
wav_files = dir(fullfile(wav_folder,"*.wav"));
midi_files = dir(fullfile(midi_folder,"*.mid"));

wav_names = string({wav_files.name});
wav_names = strrep(wav_names, '.wav', '');
midi_names = string({midi_files.name});
midi_names = strrep(midi_names, '.mid', '');
if ~isequal(midi_names,wav_names)
    disp('files must match in both folders!');
    return
end

file_names = midi_names; %since midi and wav are the same, 
                         %we can refer to only one of them
%% FINAL OUTPUT
transient_comparison = cell(3,length(file_names));
%1. Spalte Filename
%2. Spalte GroundTruth Onsets in seconds
%3. Spalte Algorithmus Onsets in seconds


%% GND Truth midi 2 time conversion
for sample = 1:length(file_names)
    tmp_name = midi_folder + "\" +  file_names(sample) + ".mid";
    midi = readmidi(tmp_name, 0);
    [Notes,endtime] = midiInfo(midi,0,[]);
    transient_comparison{1,sample} = file_names(sample);
    transient_comparison{2,sample} = Notes(:,5);
    transient_comparison{3,sample} = Notes(:,5);
end
% 3. Spalte in Notes = Midi Nr. der Tonhöhe
% 5. Spalte in Notes = Startzeitpunkt der Note
% 6. Spalte in Notes = Endzeitpunkt der Note

%% Algorithmus
for sample = 1:length(file_names)
    tmp_name = wav_folder + "\" +  file_names(sample) + ".wav";
    [sig, fs] = audioread(tmp_name);
    
    %
    %   ALGORITHM
    %
    DUMMY = 1;
    
    a=transient_comparison{2,:};
    if sample == 1
        DUMMY = a + 0.029;
        DUMMY(14) = 1000;
    else
        DUMMY = a(1:15);
        DUMMY(15) = a(1);
    end
    transient_comparison{3,sample} = DUMMY;
end

%% Evaluation
threshold = 0.03;
[tp,fp,tn] = evaluateONSETS(transient_comparison, threshold);

%[transient_comparison{1,:}]
figure;
set(gca,'TickLabelInterpreter','none');
bar_X = categorical(file_names);
bar_X = reordercats(bar_X,file_names);

bar(bar_X,[tp,fp,tn]);

legend("True Positive (correctly detected)", ... 
    "False positives (wrong detected)","True negatives (missed onsets)");
ylabel("Percentage (reference GND Truth)");
title("Performance of Onset Detection compared to GND Truth");

%% Spiderplot
opts = detectImportOptions(xlsx_path);
xlsx_data = preview(xlsx_path,opts);

figure;
createSpiderPlot(xlsx_data,tp,fp,tn);

