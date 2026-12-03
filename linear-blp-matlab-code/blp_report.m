function blp_report(est, file)
%BLP_REPORT  Summary results of blp_estimate.m: written to a text file and
%   displayed in the Command Window.
%
%   BLP_REPORT(est)         writes results.txt in the current folder
%   BLP_REPORT(est, file)   writes to the given file
%
%   The same summary as BLP_Gibbs_linear_NZ_run.m: coverage level, posterior
%   moments of every IRF (and change-in-IRF) draw, correlation between draws,
%   and the average cross-equation and serial correlations of the errors,
%   followed by every setting used (est.opts).

if nargin < 2
    file = fullfile(pwd,'results.txt');
end
c_level = est.c_level;
posterior_moments = est.posterior_moments;
avg_corrhmm = est.avg_corrhmm;
avg_corrmm = est.avg_corrmm;
avg_corr2mm = est.avg_corr2mm;
k2 = 2; %order of the second serial correlation reported (L+1 for L lagged previous-horizon disturbances)
if isfield(est, 'sc_orders')
    k2 = est.sc_orders(2);
end
label2 = sprintf('average %s-order serial correlation across all variables and horizons h>=%d', ordinal(k2), k2);

% Creates output file to store results
[output, fopen_msg] = fopen(file,'w');
if output < 0 %e.g., results.txt is open/locked in another program, or the current folder is read-only
    warning('BLP:resultsFile','Could not open results.txt for writing (%s), so the summary results are printed to the Command Window instead.', fopen_msg);
    output = 1; %1 = Command Window
end

% Print table of results into 'results.txt'
fprintf(output, 'Confidence level for equal-tailed bands\n');
fprintf(output, '        %0.8f\n', c_level);

fprintf(output, 'mean, std dev, median, lower percentile, upper percentile\n');
fprintf(output, '        %0.8f        %0.8f        %0.8f        %0.8f         %0.8f\n', posterior_moments(:, 1:5));

fprintf(output, 'correlation between draws(1, 5, 10, 20 draws apart)\n');
fprintf(output, '        %0.8f        %0.8f        %0.8f        %0.8f\n', posterior_moments(:, 6:9));

fprintf(output, 'average absolute value of sample correlations of errors across variables for each horizon\n');
fprintf(output, '        %0.8f\n', avg_corrhmm);

fprintf(output, 'average first-order serial correlation across all variables and horizon\n');
fprintf(output, '        %0.8f\n', avg_corrmm);

fprintf(output, '%s\n', label2);
fprintf(output, '        %0.8f\n', avg_corr2mm);

% Settings used (every option, including defaults), so the file records the
% full specification of the run
if isfield(est, 'opts')
    fprintf(output, '\nsettings used (see blp_defaults.m)\n');
    print_settings(output, est.opts);
end

if output > 2
    fclose(output);
end

% Display confidence level
disp('confidence level for equal-tailed bands')
disp(c_level)

% Display parameter estimates
disp('mean ~ std dev ~ median ~ lower percentile ~ upper percentile')
disp(posterior_moments(:, 1:5))

% Display correlation of draws
disp('correlation between draws(1, 5, 10, 20 draws apart)')
disp(posterior_moments(:, 6:9))

% Display average absolute value of sample correlations of errors across variables for each horizon
disp('average absolute value of sample correlations of errors across variables for each horizon')
disp(avg_corrhmm)

% Display average first-order serial correlation across all variables and horizon
disp('average first-order serial correlation across all variables and horizon')
disp(avg_corrmm)

% Display average order-(L+1) serial correlation across all variables and horizons h>=L+1
disp(label2)
disp(avg_corr2mm)
end

function print_settings(output, o)
%PRINT_SETTINGS  One line per setting: scalars and short vectors in full,
%   strings as text, and data matrices (controls, dummies) by their size.
names = fieldnames(o);
for i = 1:numel(names)
    v = o.(names{i});
    if ischar(v)
        txt = v;
    elseif isempty(v)
        txt = '[]';
    elseif (isnumeric(v) || islogical(v)) && numel(v) <= 10
        txt = mat2str(double(v(:)'), 6);
    else
        txt = sprintf('%d x %d matrix', size(v,1), size(v,2));
    end
    fprintf(output, '        %-26s %s\n', names{i}, txt);
end
end

function s = ordinal(n)
%ORDINAL  1 -> '1st', 2 -> '2nd', 3 -> '3rd', 4 -> '4th', ..., 12 -> '12th', 22 -> '22nd'
if n == 2
    s = 'second'; %keeps the baseline wording
    return
end
suffix = 'th';
if mod(n,100) < 11 || mod(n,100) > 13
    switch mod(n,10)
        case 1, suffix = 'st';
        case 2, suffix = 'nd';
        case 3, suffix = 'rd';
    end
end
s = sprintf('%d%s', n, suffix);
end
