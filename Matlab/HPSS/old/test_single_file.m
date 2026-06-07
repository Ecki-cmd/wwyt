function gnd_truth = test_single_file()

addpath("Matlab Midi Toolbox")

[midi_name,midi_path] = uigetfile("*.mid","Select file for MIDI");

%% GND Truth midi 2 time conversion
tmp_name = midi_path + "\" +  midi_name;

midi = readmidi(tmp_name, 0);
[Notes,endtime] = midiInfo(midi,0,[]);

gnd_truth = Notes(:,5);
end
