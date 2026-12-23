function [R, S] = blp_webtool_entry(endog, shock, bx, sign_restr, settings, dummies, dummy_eq) %#codegen
%BLP_WEBTOOL_ENTRY  MATLAB Coder entry point for the BLP web tool.
%
%   [R, S] = BLP_WEBTOOL_ENTRY(endog, shock, bx, sign_restr, settings, dummies, dummy_eq)
%
%   Turns the web tool's numeric settings into options for blp_estimate.m
%   (in ../matlab, the single source of truth for the
%   econometrics) and packs its results into one matrix. Settings the web
%   tool doesn't expose take their defaults in blp_defaults.m.
%
%   Inputs
%     endog      T x N   response variables (N <= 5); column 1 is the proxied
%                        variable when proxy_first = 1
%     shock      T x 1   shock / proxy series
%     bx         T x nbx block exogenous controls (0 <= nbx <= 5)
%     sign_restr N x 1   impact sign restriction per response (+1, -1, 0)
%     settings   1 x 20  see the SETTINGS table below
%     dummies    T x d   one impulse dummy per outlier date (0 <= d <= 12)
%     dummy_eq   N x d   1 where a dummy enters a response's equation, else 0
%
%   Outputs
%     R  (h_max+1) x (7*l*N + 12*N) result blocks, see RESULT LAYOUT below
%     S  1 x 10 [avg_corrh avg_corr1 avg_corr2 l k N h_max sc_orders(1:3)]
%        avg_corr2 is the average of order sc_orders(2); sc_orders are the
%        orders of the three serial correlation blocks of R: [1, L+1, L+4]
%        for L = min(scc_lags, h_max) lagged previous-horizon disturbances
%
%   SETTINGS (index: name)
%     1 p | 2 h_max | 3 monthly | 4 proxy_first | 5 trend | 6 ps_ld
%     7 leads | 8 sign_asymmetry | 9 normalize | 10 iv
%     11 shape prior (1) or uninformative (0: opts.uninformative, which also
%     drops the impact priors, sign restrictions and first-stage prior)
%     12 informative impact prior on the proxied variable | 13 prior_only
%     14 seed | 15 N0 | 16 MM
%     17 progress_every | 18 peak (shape-prior peak horizon; negative =
%     the default for the frequency: 6 quarters or 18 months) | 19 scc_lags
%     (number of lagged previous-horizon disturbances, K in the paper)
%     20 lambda_smooth (shape-prior flexibility hyperparameter)
%
%   RESULT LAYOUT (column blocks of R, in order; w = l*N)
%     LP point, LP lower, LP upper                       3 blocks of width w
%     BLP mean, BLP median, BLP lower, BLP upper         4 blocks of width w
%     SC mean/lower/upper for each order in sc_orders    9 blocks of width N
%                                  (NaN where undefined: LP-IV, proxied
%                                  variable, horizon 0)
%     Compare (positive vs negative shock) mean/lo/up    3 blocks of width N
%                                                      (zeros unless l = 2)

N = size(endog, 2);
T = size(endog, 1);

opts = struct();
opts.p = settings(1);
opts.h_max = settings(2);
opts.monthly = settings(3) ~= 0;
opts.proxy_first = settings(4);
opts.trend = settings(5);
opts.ld = settings(6);               % the web tool's long differences are Piger-Stockwell:
opts.ps = settings(6);               % ld and ps together
opts.leads = settings(7);
opts.sign_asymmetry = settings(8) ~= 0;
opts.normalize = settings(9);
opts.iv = settings(10);
shape_prior = double(settings(11) ~= 0);
opts.uninformative = 1 - shape_prior;
opts.smoothing = shape_prior;
opts.impact_prior = shape_prior;     % the weak impact priors stay on without the informative one
if settings(12) ~= 0
    opts.lambda_impact = 0.5;        % the default in blp_defaults.m
else
    opts.lambda_impact = 15;         % as weak as lambda_impact_others
end
opts.prior_iv = shape_prior*settings(12);  % the first-stage prior follows the informative impact prior
opts.prior_only = settings(13) ~= 0;
opts.seed = settings(14);
opts.N0 = settings(15);
opts.MM = settings(16);
opts.print_every = settings(17);
opts.scc_lags = settings(19);
opts.lambda_smooth = settings(20);
opts.verbose = false;
opts.show_progress = true;           % progress reaches the web tool via coder.ceval
% (Fields are only written here, never read: MATLAB Coder fixes a struct's
% fields once one is read)
if settings(18) >= 0
    opts.peak = settings(18);        % user-chosen peak horizon
elseif settings(3) ~= 0
    opts.peak = 18;                  % the monthly default in blp_defaults.m
else
    opts.peak = 6;                   % the quarterly default in blp_defaults.m
end
opts.controls = 0;
opts.dummies = dummies;
opts.dummy_equations = dummy_eq;
% No controls arrive as a T x 0 matrix: the code's `~isequal(bx, 0)` test
% then adds zero columns, the same as the run script's `= 0`.
opts.block_exogenous_controls = bx;
opts.sign_restrictions = sign_restr;
if any(sign_restr ~= 0) && shape_prior ~= 0
    opts.sign_lag = 0;               % impact-only restrictions in the web tool
else
    opts.sign_lag = -1;
end

est = blp_estimate(endog, shock, opts);

H = opts.h_max + 1;
compare = zeros(H, 3*N);             % positive vs negative shock (l = 2 only)
if est.l == 2
    compare = [est.Bayes_irfs_compare, est.Bayes_irfs_lower_compare, est.Bayes_irfs_upper_compare];
end
R = [est.irfs, est.irfs_lower, est.irfs_upper, ...
     est.Bayes_irfs, est.Bayes_irfs_median, est.Bayes_irfs_lower, est.Bayes_irfs_upper, ...
     est.sc_pe, est.sc_lower, est.sc_upper, est.sc2_pe, est.sc2_lower, est.sc2_upper, ...
     est.sc5_pe, est.sc5_lower, est.sc5_upper, compare];
S = [est.avg_corrhmm, est.avg_corrmm, est.avg_corr2mm, est.l, est.k, N, opts.h_max, est.sc_orders];
end
