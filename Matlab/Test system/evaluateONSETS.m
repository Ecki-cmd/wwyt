function [tp,fp,tn] = evaluateONSETS(transient_comparison, threshold)
% This function evaluates the onset detections of an algorithm in 
% comparison to the ground truth of the midi data

% Arguments:
% - transient_comparison:
% ------ A cell which contains filename,gnd truths and detected onsets (in sec)
%
% - threshold:
% ------ A number specifiyng the region of TRUE counted onsets

% Output
% - tp:
% ------ True positives, indices correspond to samples, value is the percentage 
%        of correctly detected onsets
% - fp:
% ------ False positives, indices correspond to samples, value is the percentage 
%        of wrongly detected onsets
% - tn:
% ------ True negatives, indices correspond to samples, value is the percentage 
%        of indices of missed onsets

%2023 Jonathan Wögerbauer

[~,N_samples] = size(transient_comparison);

tp = zeros(N_samples,1);
fp = zeros(N_samples,1);
tn = zeros(N_samples,1);

for sample = 1: N_samples
    tmp_gnd = transient_comparison{2,sample};
    tmp_det = transient_comparison{3,sample};
   
    N_onsets = length(tmp_gnd);
    tp_count = 0;
    fp_count = 0;
    tn_count = 0;
    
    for onset = 1:length(tmp_det)
        time_dif = tmp_gnd - tmp_det(onset,1);
        hit_onset = find(abs(time_dif) <= threshold);
        if isempty(hit_onset)
            fp_count = fp_count + 1;
        else
            tp_count = tp_count + 1;
            [~,idx] = min(abs(time_dif));
            tmp_gnd(idx) = []; %avoid double detection
        end
    end
    tn_count = length(tmp_gnd);
    
    %percentage evaluation
    tp(sample) = tp_count / N_onsets;
    fp(sample) = fp_count / N_onsets;
    tn(sample) = tn_count / N_onsets;
end