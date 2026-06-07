function [GT] = getGT_allInstrumentsBach(matFile,AudioFile)
% basierend auf getGroundtruth_all_Instruments.m
% cd ('C:\Users\p1016\Documents\Lehre\MIR_VU\Einheit_07_MultiPitchAnalyse\ATM_Bach\01-AchGottundHerr')
%
% Einlesen der Grundwahrheiten für alle Instrumente aus  
% Bach10 Dataset - A Versatile Polyphonic Music Dataset, Zhiyao Duan and Bryan Pardo
% This dataset can be freely downloaded at http://music.cs.northwestern.edu/data/Bach10.html
%
% ad Groundtruth
% Details see dataset manual - chapter 4.
%
% Stand 01.12. 2021 AS

%load('01-AchGottundHerr-GTNotes.mat')
load(matFile)
%[sigMult,fs] = audioread('01-AchGottundHerr_4Kanal.wav');
[sigMult,fs] = audioread(AudioFile);

%% midi / freq conversion
midi2freq = @(m) 440*2.^((m-69)./12);
freq2midi = @(f) 69 + 12*log2(f/440);

for Inst = 1:4 % Element [1:4] 
    % Violin ... 1.Inst., % Clarinet.., % Saxphone.., % Bassoon... 4.Inst.

    sig = sigMult(Inst,:);


    NumNotes = length(GTNotes{Inst}); % Anzahl der gespielten Töne für jeweiliges Instrument
    tstart = (GTNotes{Inst,1}{1}(1,1)-1)*0.01; % 0.23 + (#frame-1)*0.01
    tstop = (GTNotes{Inst,1}{end}(1,end)-1)*0.01; % # frame
    t_Inst = tstart:0.01:tstop;

    %% Einlesen der Grundwahrheit ...

    % Datenvektoren für Grundwahrheiten werden Ton für Ton eingelesen und konkatenativ aufgebaut
    % da pro Ton unterschiedliche Dauern vorliegen und die Onsets der unterschiedlichen Instrument 
    % "NICHT identisch sind !
    tcat = [];
    midicat = [];
    
    for ii = 1: NumNotes

        temp2D = GTNotes{Inst}{ii}; % first row = time in # frames, second row = freq. in midi
        
        tcat = [tcat,temp2D(1,:)];
        midicat = [midicat,temp2D(2,:)];
        
        onsets(ii) = 0.01*temp2D(1,1); % Zeitpunkt der Toneinsätze - "Grundwahrheit Onsets"
        notes(ii) = midi2freq(temp2D(2,1)); % Tonhöhe - "quantisierte Grundwahrheit Frequenz"
        duration(ii) = 0.01*(length(temp2D(1,:))-1); % Tondauer  - "Frame-quantisierte Dauer"
       
    end
    GT{Inst}.t = 0.01*tcat;
    GT{Inst}.freq = midi2freq(midicat);
    GT{Inst}.midi = midi2freq(round(midicat));
    GT{Inst}.onsets = onsets;
    GT{Inst}.notes = notes;
    GT{Inst}.duration = duration;
    
end

% figure(1),
% for Inst = 1:4
%     stem(GT{Inst}.t,GT{Inst}.freq,'filled','MarkerSize',6,'LineStyle','none')
%     hold on, stem(GT{Inst}.onsets,GT{Inst}.notes,'MarkerSize',8,'MarkerEdgeColor','red'),
% end
% title('Markierte Toneinsätze mit Tonhöhe pro Frame ohne Midi-Quantisierung'),xlabel('Zeit t/[s]'),ylabel('Frequenz f/[Hz]'),grid on
% legend('Tonhöhen','Toneinsätze')

    