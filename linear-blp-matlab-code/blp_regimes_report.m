function blp_regimes_report(est, file)
%BLP_REGIMES_REPORT  Summary results of blp_regimes_estimate.m: written to a
%   text file and displayed in the Command Window.
%
%   BLP_REGIMES_REPORT(est)         writes results.txt in the current folder
%   BLP_REGIMES_REPORT(est, file)   writes to the given file
%
%   The same summary as BLP_Gibbs_regimes_NZ_run.m: coverage level, posterior
%   moments of every IRF (and change-in-IRF) draw with the threshold last,
%   correlation between draws, the average cross-equation and serial
%   correlations of the errors and, when the threshold is estimated, the
%   threshold estimate; followed by the settings that matter for this run
%   (est.opts has them all).

if nargin < 2
    file = fullfile(pwd,'results.txt');
end
c_level = est.c_level;
posterior_moments = est.posterior_moments;
k2 = est.sc_orders(2); %order of the second serial correlation reported (L+1 for L lagged previous-horizon disturbances)
if k2 == 2
    ord2 = 'second'; %keeps the baseline wording
else
    ord2 = ordinal_fcn(k2);
end
label2 = sprintf('average %s-order serial correlation across all variables and horizons h>=%d', ord2, k2);

% Creates output file to store results
[output, fopen_msg] = fopen(file,'w');
if output < 0 %e.g., results.txt is open/locked in another program, or the current folder is read-only
    warning('BLP:resultsFile','Could not open results.txt for writing (%s), so the summary results are printed to the Command Window instead.', fopen_msg);
    output = 1; %1 = Command Window
end

outs = output;
if output ~= 1
    outs = [output, 1]; %the file, then the Command Window
end
for out = outs
    fprintf(out, 'Confidence level for equal-tailed bands\n');
    fprintf(out, '        %0.4f\n', c_level);
    if out == output
        fprintf(out, 'mean, std dev, median, lower percentile, upper percentile\n');
        fprintf(out, '        %0.4f        %0.4f        %0.4f        %0.4f         %0.4f\n', posterior_moments(:, 1:5));
        fprintf(out, 'correlation between draws(1, 5, 10, 20 draws apart)\n');
        fprintf(out, '        %0.4f        %0.4f        %0.4f        %0.4f\n', posterior_moments(:, 6:9));
    end
    fprintf(out, 'average absolute value of sample correlations of errors across variables for each horizon\n');
    fprintf(out, '        %0.4f\n', est.avg_corrhmm);
    fprintf(out, 'average first-order serial correlation across all variables and horizon\n');
    fprintf(out, '        %0.4f\n', est.avg_corrmm);
    fprintf(out, '%s\n', label2);
    fprintf(out, '        %0.4f\n', est.avg_corr2mm);
    if est.estimate_threshold
        if isfield(est, 'threshold_fallback') && est.threshold_fallback
            f = est.flat;
            fprintf(out, 'NOTE: with the flat prior (%g%% trimmed at each end), the threshold estimate piled up at an end of its range\n', f.threshold_trim);
            fprintf(out, '      (estimate %0.4f, %0.4f in original units, at the %0.4f percentile; posterior probability within 2.5\n', ...
                f.threshold_level_bayes, f.threshold_original_units, f.threshold_prctile);
            fprintf(out, '      percentile points of the lower and upper ends %0.4f and %0.4f), so the results are for the informative prior\n', ...
                f.threshold_bound_mass(1), f.threshold_bound_mass(2));
        end
        fprintf(out, 'threshold estimate and standard deviation (standardized transition variable)\n');
        fprintf(out, '        %0.4f        %0.4f\n', est.threshold_level_bayes, est.threshold_sd);
        fprintf(out, 'percentile of threshold estimate\n');
        fprintf(out, '        %0.4f\n', est.threshold_prctile);
        fprintf(out, 'threshold value for original (pre-standardized) transition variable\n');
        fprintf(out, '        %0.4f\n', est.threshold_original_units);
        fprintf(out, 'posterior standard deviation of threshold for original transition variable\n');
        fprintf(out, '        %0.4f\n', est.threshold_sd_original);
        fprintf(out, 'calibrated threshold level (starting value) for original transition variable and percentile of zero\n');
        fprintf(out, '        %0.4f        %0.4f\n', est.threshold_level_fixed_original, est.zero_prctile);
        fprintf(out, 'lower and upper bounds on threshold for original transition variable\n');
        fprintf(out, '        %0.4f        %0.4f\n', est.threshold_lower*est.sigma_indicator, est.threshold_upper*est.sigma_indicator);
        if isfield(est, 'threshold_prior_space') && strcmp(est.threshold_prior_space, 'level')
            space_txt = ' (level version: Beta density at the percentile used as a density over the value)';
        else
            space_txt = '';
        end
        if strcmp(est.threshold_prior, 'flat')
            fprintf(out, 'threshold prior: flat on the percentile between the bounds (%g%% trimmed at each end)%s\n', est.threshold_trim, space_txt);
        elseif isempty(est.threshold_prior_center)
            fprintf(out, 'threshold prior: Beta(%.4f, %.4f) on the percentile%s\n', est.a0_beta, est.b0_beta, space_txt);
        else
            fprintf(out, 'threshold prior: Beta on the percentile, centred at the %.1fth percentile, concentration %.0f%s\n', ...
                100*est.threshold_prior_center, est.a0_beta+est.b0_beta, space_txt);
        end
        if ~any(isnan(est.threshold_bound_mass))
            fprintf(out, 'posterior probability within 2.5 percentile points of the lower and upper ends of the range\n');
            fprintf(out, '        %0.4f        %0.4f\n', est.threshold_bound_mass(1), est.threshold_bound_mass(2));
            if est.threshold_at_bound
                fprintf(out, 'WARNING: the threshold estimate piles up at an end of its range; consider threshold_prior = ''informative'' with a prior mean\n');
            end
            if isfield(est, 'threshold_few_obs') && est.threshold_few_obs
                fprintf(out, 'WARNING: the threshold estimate leaves fewer than 10%% of observations in one regime\n');
            end
        end
        fprintf(out, 'smoothing parameter gamma\n');
        fprintf(out, '        %0.4f\n', est.logistic_gamma_bayes);
    end
    if out == output && isfield(est, 'opts')
        fprintf(out, '\nsettings that matter for this run (all settings and defaults: blp_defaults.m; a0_beta, b0_beta and threshold_level as used, after any recentring)\n');
        print_settings_fcn(out, relevant_settings_fcn(est.opts));
    end
end

if output > 2
    fclose(output);
end
end
