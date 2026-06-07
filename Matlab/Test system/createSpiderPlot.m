function createSpiderPlot(xlsx_data,tp,fp,tn)
% This function creates 3 spiderplots for each of tp,fp,tn.
% The plots itself contain all the samples and the amplitude in each
% direction is based on the corresponding percentage (either tp,tn,fp)

% Arguments:
%
% - xlsx_data:
% ------ a a table, containing the features of the samples
%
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

width_mult = 2;
N_samples = length(tp);

features=xlsx_data.Properties.VariableNames;
features = features(2:end);
N_features = length(features);

ax_lim = [zeros(1,N_features);10*ones(1,N_features)];
data_spider = zeros(N_samples,N_features);
width_tp = exp(tp)*width_mult; %eventuell besseres scaling überlegen
width_fp = exp(fp)*width_mult; %eventuell besseres scaling überlegen
width_tn = exp(tn)*width_mult; %eventuell besseres scaling überlegen

names_spider = xlsx_data.(1);

for feature=1:N_features
    data_spider(:,feature) = xlsx_data.(feature+1);
end

t = tiledlayout(2, 2);

% True positives
nexttile;
spider_plot_R2019b(data_spider,'AxesLimits', ax_lim, ...
                    'AxesLabels',features,...
                    'LineWidth', width_tp);
%legend(names_spider);
title("True Positive (correctly detected)");


% False positives
nexttile;
spider_plot_R2019b(data_spider,'AxesLimits', ax_lim,...
                    'AxesLabels',features,...
                    'LineWidth', width_fp);
%legend(names_spider);
title("False positives (wrong detected)");


% True positives
nexttile(3, [1, 2]);
spider_plot_R2019b(data_spider,'AxesLimits', ax_lim, ...
                    'AxesLabels',features,...
                    'LineWidth', width_tn);

title("True negatives (missed onsets)");

leg = legend(names_spider);
leg.Layout.Tile = 'north';
end