function synth = addSyntheticOffsets(sig,onset_vec,offset_vec)

[~,len_offset] = size(offset_vec);
[~,len_onset] = size(onset_vec);
[~, len_sig] = size(sig);
for i = 1:min(len_onset,len_offset) -1
    temp_off = round(offset_vec(i));
    temp_on = round(onset_vec(i+1));
    if temp_on > len_sig
        break;
    end
    sig(1,temp_off:temp_on) = 0;
end
synth = sig.';
end
