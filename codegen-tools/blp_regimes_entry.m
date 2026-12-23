function [R, W, G, S] = blp_regimes_entry(endog, shock, tv, bx, sign_restr, settings, dummies, dummy_eq) %#codegen
%BLP_REGIMES_ENTRY  MATLAB Coder entry point for the state-dependent model.
%
%   [R, W, G, S] = BLP_REGIMES_ENTRY(endog, shock, tv, bx, sign_restr, settings, dummies, dummy_eq)
%
%   Turns the web tool's numeric settings into options for
%   blp_regimes_estimate.m (in ../matlab) and packs its
%   results into matrices. Settings the web tool doesn't expose take their
%   defaults in blp_defaults.m (model 'regimes').
%
%   Inputs
%     endog      T x N   response variables (N <= 5); column 1 is the proxied
%                        variable when proxy_first = 1
%     shock      T x 1   shock series
%     tv         T x 1   transition variable, in its original units
%     bx         T x nbx block exogenous controls (0 <= nbx <= 5)
%     sign_restr N x 1   impact sign restriction per response (+1, -1, 0)
%     settings   1 x 24  see the SETTINGS table below
%     dummies    T x d   one impulse dummy per outlier date (0 <= d <= 12)
%     dummy_eq   N x d   1 where a dummy enters a response's equation, else 0
%
%   Outputs
%     R  (h_max+1) x (18*N + 3*N + 9*N) result blocks, see RESULT LAYOUT below
%     W  T x 2   weight on regime 0 over time: at the estimated (or fixed)
%                threshold, then at the starting/calibrated threshold
%     G  n x 4   threshold grid (original units), posterior density, prior
%                density (both per original unit) and the grid's percentile
%                (0 to 1); n = 0 when the threshold is fixed
%     S  1 x 18  [threshold, its percentile (0 to 1), posterior sd, starting/
%                calibrated threshold, posterior mass near the lower and the
%                upper end, piles up at an end (0/1), fewer than 10% of
%                observations in a regime (0/1), N, h_max,
%                estimate_threshold, sd of the transition variable,
%                avg_corrh, avg_corr1, avg_corr2, sc_orders(1:3)] (the last
%                six as in blp_webtool_entry.m)
%
%   SETTINGS (index: name)
%     1 p | 2 h_max | 3 monthly | 4 trend | 5 ps_ld | 6 leads | 7 normalize
%     8 informative impact prior on the proxied variable | 9 seed | 10 N0
%     11 MM | 12 progress_every
%     13 estimate_threshold | 14 threshold level: 0 default, 1 value,
%     2 percentile | 15 level | 16 flat prior (1) or informative (0)
%     17 prior centre: 0 default (the median), 1 value, 2 percentile
%     18 centre | 19 logistic_gamma | 20 peak (negative = the default for
%     the frequency) | 21 scc_lags | 22 lambda_smooth | 23 prior_only
%     24 proxy_first
%
%   RESULT LAYOUT (column blocks of R, in order). Blocks of width 2N hold,
%   for each response, regime 0 (low transition variable) then regime 1.
%     LP point, lower, upper at the starting/calibrated threshold   3 x 2N
%     LP point, lower, upper at the estimated threshold             3 x 2N
%     BLP mean, lower, upper                                        3 x 2N
%     BLP regime 0 minus regime 1: mean, lower, upper               3 x N
%     Serial correlation of the residuals at each of sc_orders:
%     mean, lower, upper (95%)                                      9 x N

% Optional settings are empty when not set: variable-size, so blp_regimes_estimate
% can test them with isempty (a fixed [] could not hold a value)
level = zeros(0,1); level_pct = zeros(0,1); cval = zeros(0,1); cpct = zeros(0,1); none = zeros(0,1);
coder.varsize('level', 'level_pct', 'cval', 'cpct', 'none', [1 1], [true true]);
if settings(14) == 1
    level = settings(15);
elseif settings(14) == 2
    level_pct = settings(15);
end
if settings(17) == 1
    cval = settings(18);
elseif settings(17) == 2
    cpct = settings(18);
end
prior = 'informative';
coder.varsize('prior', [1 11], [false true]);
if settings(16) ~= 0
    prior = 'flat';
end

opts = struct();
opts.p = settings(1);
opts.h_max = settings(2);
opts.monthly = settings(3) ~= 0;
opts.trend = settings(4);
opts.ld = settings(5);               % long differences are Piger-Stockwell: ld and ps together
opts.ps = settings(5);
opts.leads = settings(6);
opts.normalize = settings(7);
opts.proxy_first = settings(24);
opts.impact_prior = 1;               % the weak impact priors stay on without the informative one
if settings(8) ~= 0
    opts.lambda_impact = 0.5;        % the default in blp_defaults.m
else
    opts.lambda_impact = 15;         % as weak as lambda_impact_others
end
opts.seed = settings(9);
opts.N0 = settings(10);
opts.MM = settings(11);
opts.print_every = settings(12);
opts.scc_lags = settings(21);
opts.lambda_smooth = settings(22);
opts.prior_only = settings(23) ~= 0;
opts.estimate_threshold = settings(13) ~= 0;
opts.threshold_level = level;
opts.threshold_level_pct = level_pct;
opts.threshold_prior = prior;
opts.threshold_prior_center_value = cval;
opts.threshold_prior_center_pct = cpct;
opts.logistic_gamma = settings(19);
% blp_regimes_estimate's own defaults, passed explicitly so their types are fixed
opts.threshold_trim = 10*(settings(16) ~= 0);
opts.threshold_lower = none;
opts.threshold_upper = none;
opts.grid_spacing = 'percentile';    % what an empty grid_spacing becomes with the collapsed sampler
opts.verbose = false;
opts.show_progress = true;           % progress reaches the web tool via coder.ceval
if settings(20) >= 0
    opts.peak = settings(20);
elseif settings(3) ~= 0
    opts.peak = 18;                  % the monthly default in blp_defaults.m
else
    opts.peak = 6;                   % the quarterly default in blp_defaults.m
end
opts.controls = 0;
opts.dummies = dummies;
opts.dummy_equations = dummy_eq;
opts.block_exogenous_controls = bx;  % none: T x 0, the same as the run script's 0
opts.sign_restrictions = sign_restr;
if any(sign_restr ~= 0)
    opts.sign_lag = 0;               % impact-only restrictions in the web tool
else
    opts.sign_lag = -1;
end

est = blp_regimes_estimate(endog, shock, tv, opts);
N = size(endog, 2);
H = opts.h_max + 1;

R = [est.irfs, est.irfs_lower, est.irfs_upper, ...
     est.irfs_bayes_threshold, est.irfs_bayes_threshold_lower, est.irfs_bayes_threshold_upper, ...
     est.Bayes_irfs, est.Bayes_irfs_lower, est.Bayes_irfs_upper, ...
     est.irfs_diff_regimes, est.irfs_diff_regimes_lower, est.irfs_diff_regimes_upper, ...
     sc_bands(est.corrmm, N, H), sc_bands(est.corr2mm, N, H), sc_bands(est.corr5mm, N, H)];
W = [est.regime_weights_bayes(:), est.regime_weights(:)];
G = [est.threshold_grid(:), est.threshold_post_density(:), est.threshold_prior_density(:), est.threshold_grid_p(:)];
S = [est.threshold_original_units, est.threshold_prctile, est.threshold_sd_original, ...
     est.threshold_level_fixed_original, est.threshold_bound_mass(1), est.threshold_bound_mass(2), ...
     double(est.threshold_at_bound), double(est.threshold_few_obs), size(endog, 2), opts.h_max, ...
     double(opts.estimate_threshold), est.sigma_indicator, ...
     est.avg_corrhmm, est.avg_corrmm, est.avg_corr2mm, est.sc_orders];
end

function B = sc_bands(draws, N, H)
% Mean and 95% band of a serial correlation by horizon, as blp_estimate.m
% reports them for the linear model (moments_fcn rows: N per horizon)
m = moments_fcn(draws, 0.95);
B = [reshape(m(:,1), N, H)', reshape(m(:,4), N, H)', reshape(m(:,5), N, H)'];
end
