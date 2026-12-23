function o = blp_defaults(opts, T, internal, model) %#codegen
%BLP_DEFAULTS  Every BLP setting with its default, in one place.
%
%   o = BLP_DEFAULTS(opts, T)
%   o = BLP_DEFAULTS(opts, T, internal)
%   o = BLP_DEFAULTS(opts, T, [], 'regimes')
%
%   Returns a struct with every setting of blp_estimate.m and
%   BLP_gibbs_linear_core.m (model 'linear', the default) or of
%   blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'):
%   the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default
%   dummies). Frequency-dependent defaults follow opts.monthly.
%
%   An option name that is not in the list below (e.g., a typo such as
%   opts.lambda_smoth) stops with an error naming it, rather than being
%   silently ignored. (This check runs in MATLAB only, not in the web tool's
%   compiled code, which sets its own options.)
%
%   The optional third input adds the internal settings that blp_estimate.m
%   derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x,
%   orthogonalize).
%
%   If you use this BLP method and code, please cite "Diminishing Monetary
%   Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by
%   Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming).
%
%   SETTINGS AND DEFAULTS (quarterly / monthly where they differ)
%   See BLP_Gibbs_linear_NZ_run.m for what each one does.
%
%   Data and specification
%     controls 0, block_exogenous_controls 0, dummies [] (T x d dummies,
%     e.g. one per outlier date from dummies_from_dates_fcn.m),
%     dummy_equations [] (N x d 0/1: which response variables' equations
%     each dummy enters, or a vector of one equation number per dummy; [] =
%     all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies
%     for the first and the second variable's equation only, as for the ZLB
%     and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1,
%     iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if
%     prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1
%   Serial correlation control
%     neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon
%     disturbances; old name control_truncation also accepted),
%     minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9,
%     scc_offset 0 / 2
%       With scc_lags > 1, the prior on the coefficient on lag j of the
%       previous-horizon disturbances has mean mean_decay^(j-1) and standard
%       deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has
%       standard deviation lambda_controls at either frequency; quarterly
%       gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly
%       prior at matching horizons (monthly lag 3k vs quarterly lag k).
%   Shape prior and other priors
%     smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18,
%     base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1,
%     iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5,
%     lambda_impact_others 15, sign_lag -1, sign_restrictions []
%     uninformative 0 (1 = the paper's uninformative prior: no shape prior,
%       impact priors or sign restrictions, and no first-stage prior with
%       IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with
%       minnesota_lr and minnesota_lags 0; only the priors on the residual
%       variance and on the serial correlation control's coefficients stay
%       proper, plus the regime-difference and threshold priors in the regimes
%       model. Setting any of those options to a conflicting value is an
%       error. prior_only is not allowed, since the impulse responses then
%       have an essentially flat prior)
%   Sampler and output
%     N0 25, MM 475, seed [] (none), verbose true, show_progress true,
%     print_every 500
%   Defaults that differ for the regimes model (smooth-transition regime
%   switching), matching the paper's nonlinear baseline (except where the
%   threshold prior is centred: the median by default, the percentile of
%   zero in the paper and the NZ run script)
%     ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000,
%     MM 3000
%   Regimes model only. Values are in the transition variable's original
%   units and percentiles in percent (e.g. 50 for the median)
%     estimate_threshold true, logistic_gamma 3 (transition smoothness, on
%     the transition variable divided by its standard deviation),
%     threshold_level [] (imposed threshold as a value) or
%     threshold_level_pct [] (as a percentile); used as the threshold when
%     estimate_threshold is false, for the classical LP comparison, and as
%     the starting value when estimated. An imposed threshold must be
%     between the 10th and 90th percentiles. If neither is set: the median
%     (imposed) or the prior's centre (estimated). The NZ run script sets
%     threshold_level 0.
%     threshold_prior 'informative' (Beta prior on the threshold's
%     percentile with concentration a0_beta+b0_beta = 200, which avoids
%     estimates piling up at the edges in small samples) or 'flat' (flat
%     prior on the threshold's percentile between trimming bounds),
%     threshold_prior_center_pct [] or threshold_prior_center_value [] (for
%     'informative': the prior's centre as a percentile, e.g. 50, or as a
%     value; it must be between the 10th and 90th percentiles. If neither is
%     set, beta_center_zero 1 centres it at the percentile where the
%     transition variable is 0; otherwise (beta_center_zero 0, the default)
%     at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets
%     threshold_prior_center_value 0), threshold_trim [] (percent of
%     observations trimmed at each end of the threshold's range: 10 for
%     'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the
%     Beta or flat prior is literally on the threshold's percentile,
%     interpolating between the sorted data; 'level' is the version behind
%     the paper's results before December 2026, which used the Beta density
%     at the empirical percentile as a density over the threshold's value),
%     threshold_flat_fallback false (true: with 'flat', if the posterior
%     piles up at an end of the range, re-estimate with the informative
%     prior and report that instead, keeping the flat-prior results in
%     est.flat; false reports the flat-prior results with a warning),
%     a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler
%     'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are
%     alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing ''
%     ('percentile' for 'collapsed', 'level' for 'griddy'),
%     threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses
%     every horizon), threshold_loglik_weight 1, threshold_lower [] and
%     threshold_upper [] (limits of the threshold's range, original units;
%     [] = the threshold_trim and 100-threshold_trim percentiles of the
%     transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the
%     difference between regimes' coefficients on non-shock regressors other
%     than the intercept; Inf = off), regime_diff_intercept false,
%     proposal_scale 0.00025 and t_nu 3 (for 'mh')
%   Advanced / legacy (not needed for the paper's specifications)
%     sc_orders [] (orders of the three serial correlation diagnostics;
%     [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g.
%     [1 2 5] with one lag; set [1 2 5] to compare runs with more lags),
%     scc_origin 'same' ('next' reproduces the pre-November-2026 control
%     with long differences), scc_control 'disturbance' ('projection_error'
%     is the alternative in the paper's footnote), minnesota_lr 0,
%     lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0,
%     lambda_lags 1, horizon_expand 0

if nargin < 1
    opts = struct();
end
if nargin < 4
    model = 'linear';
end
regimes = strcmp(model, 'regimes');

%% Catch misspelled or unknown options (MATLAB only)
if coder.target('MATLAB')
    known = {'controls','block_exogenous_controls','dummies','dummy_equations','dummies1','dummies2', ...
        'sign_asymmetry','monthly','proxy_first','iv','p','h_max','normalize', ...
        'c_level','ld','ps','trend','prior_only','leads', ...
        'neweywest','ac','scc_lags','control_truncation','minnesota_controls', ...
        'lambda_controls','mean_decay','scc_offset', ...
        'smoothing','lambda_smooth','gamma_lr','peak','base', ...
        'minnesota_variance','lambda_var','prior_iv','iv_prior_mean','iv_prior_var', ...
        'impact_prior','lambda_impact','lambda_impact_others','sign_lag','sign_restrictions','uninformative', ...
        'N0','MM','seed','verbose','show_progress','print_every', ...
        'scc_origin','scc_control','minnesota_lr','lambda_irf','minnesota_lags', ...
        'lambda_lags','horizon_expand','sc_orders', ...
        'norm_sign','l','n_x','orthogonalize'}; %last four: internal, set by blp_estimate.m
    if regimes
        known = [known, {'estimate_threshold','logistic_gamma','threshold_level', ...
            'threshold_level_pct','a0_beta','b0_beta','beta_center_zero', ...
            'threshold_prior','threshold_prior_center_pct','threshold_prior_center_value','threshold_trim','threshold_flat_fallback', ...
            'threshold_sampler','collapsed_ngrid','griddy_ngrid','grid_spacing','threshold_prior_space', ...
            'threshold_loglik_horizons','threshold_loglik_weight','threshold_lower', ...
            'threshold_upper','lambda_regime_diff','regime_diff_intercept', ...
            'proposal_scale','t_nu'}];
    end
    given = fieldnames(opts);
    unknown = given(~ismember(given, known));
    if ~isempty(unknown)
        error('BLP:unknownOption', ['Unknown option(s): %s. Check the spelling ', ...
            '(the full list of options is in blp_defaults.m).'], strjoin(unknown', ', '));
    end
end

%% Frequency
monthly = getopt(opts, 'monthly', 0);
prior_only = getopt(opts, 'prior_only', 0);

%% Number of lagged previous-horizon disturbances (old name: control_truncation)
if isfield(opts, 'scc_lags') && isfield(opts, 'control_truncation')
    if ~isequal(opts.scc_lags, opts.control_truncation)
        error('BLP:sccLags', 'opts.scc_lags and opts.control_truncation (its old name) are both set, to different values. Set only opts.scc_lags.');
    end
end
scc_lags = getopt(opts, 'scc_lags', getopt(opts, 'control_truncation', 1));
if ~(isscalar(scc_lags) && scc_lags >= 1 && scc_lags == floor(scc_lags))
    error('BLP:sccLags', 'opts.scc_lags must be a whole number of at least 1 (values of h_max or more include every lower-horizon disturbance).');
end

%% Frequency-dependent defaults
if monthly
    h_max_d = 60;  gamma_lr_d = 0.999;  peak_d = 18;  base_d = 20;
    mean_decay_d = 0.9;  scc_offset_d = 2;  p_d = 12;
else
    h_max_d = 20;  gamma_lr_d = 0.99;   peak_d = 6;   base_d = 12;
    mean_decay_d = 0.75; scc_offset_d = 0;  p_d = 4;
end
%% Model-dependent defaults
if regimes
    ld_d = 1; ps_d = 1; normalize_d = 1; sign_lag_d = 0; N0_d = 1000; MM_d = 3000;
else
    ld_d = 0; ps_d = 0; normalize_d = 0; sign_lag_d = -1; N0_d = 25; MM_d = 475;
end

if prior_only
    c_level_d = 0.99;
else
    c_level_d = 0.68;
end

%% Build the full settings struct (fields are only written here, never read)
o = struct();
% Data and specification
o.controls                 = getopt(opts, 'controls', 0);
o.block_exogenous_controls = getopt(opts, 'block_exogenous_controls', 0);
o.dummies                  = getopt(opts, 'dummies', []);
o.dummy_equations          = getopt(opts, 'dummy_equations', []);
o.dummies1                 = getopt(opts, 'dummies1', zeros(T,1));
o.dummies2                 = getopt(opts, 'dummies2', zeros(T,1));
o.sign_asymmetry           = getopt(opts, 'sign_asymmetry', false);
o.monthly                  = monthly;
o.proxy_first              = getopt(opts, 'proxy_first', 1);
o.iv                       = getopt(opts, 'iv', 0);
o.p                        = getopt(opts, 'p', p_d);
o.h_max                    = getopt(opts, 'h_max', h_max_d);
if getopt(opts, 'proxy_first', 1) == 0
    normalize_d = 0; %no proxied variable to normalize by
end
o.normalize                = getopt(opts, 'normalize', normalize_d);
o.c_level                  = getopt(opts, 'c_level', c_level_d);
o.ld                       = getopt(opts, 'ld', ld_d);
o.ps                       = getopt(opts, 'ps', ps_d);
o.trend                    = getopt(opts, 'trend', 1);
o.prior_only               = prior_only;
o.leads                    = getopt(opts, 'leads', 1);
% Serial correlation control
o.neweywest                = getopt(opts, 'neweywest', 1);
o.ac                       = getopt(opts, 'ac', 1);
o.scc_lags                 = scc_lags;
o.minnesota_controls       = getopt(opts, 'minnesota_controls', 1);
o.lambda_controls          = getopt(opts, 'lambda_controls', 1/3);
o.mean_decay               = getopt(opts, 'mean_decay', mean_decay_d);
o.scc_offset               = getopt(opts, 'scc_offset', scc_offset_d);
% Shape prior and other priors
o.smoothing                = getopt(opts, 'smoothing', 1);
o.lambda_smooth            = getopt(opts, 'lambda_smooth', 8);
o.gamma_lr                 = getopt(opts, 'gamma_lr', gamma_lr_d);
o.peak                     = getopt(opts, 'peak', peak_d);
o.base                     = getopt(opts, 'base', base_d);
o.minnesota_variance       = getopt(opts, 'minnesota_variance', 1);
o.lambda_var               = getopt(opts, 'lambda_var', 50);
o.prior_iv                 = getopt(opts, 'prior_iv', 1);
o.iv_prior_mean            = getopt(opts, 'iv_prior_mean', 1);
o.iv_prior_var             = getopt(opts, 'iv_prior_var', 0.5^2);
o.impact_prior             = getopt(opts, 'impact_prior', 1);
o.lambda_impact            = getopt(opts, 'lambda_impact', 0.5);
o.lambda_impact_others     = getopt(opts, 'lambda_impact_others', 15);
o.sign_lag                 = getopt(opts, 'sign_lag', sign_lag_d);
o.sign_restrictions        = getopt(opts, 'sign_restrictions', []);
uninformative              = getopt(opts, 'uninformative', 0);
o.uninformative            = uninformative;
% Sampler and output
o.N0                       = getopt(opts, 'N0', N0_d);
o.MM                       = getopt(opts, 'MM', MM_d);
o.seed                     = getopt(opts, 'seed', []);
o.verbose                  = getopt(opts, 'verbose', true);
o.show_progress            = getopt(opts, 'show_progress', true);
o.print_every              = getopt(opts, 'print_every', 500);
% Advanced / legacy
o.scc_origin               = getopt(opts, 'scc_origin', 'same');
o.scc_control              = getopt(opts, 'scc_control', 'disturbance');
o.sc_orders                = getopt(opts, 'sc_orders', []);
o.minnesota_lr             = getopt(opts, 'minnesota_lr', 0);
o.lambda_irf               = getopt(opts, 'lambda_irf', 30);
o.minnesota_lags           = getopt(opts, 'minnesota_lags', 0);
o.lambda_lags              = getopt(opts, 'lambda_lags', 1);
o.horizon_expand           = getopt(opts, 'horizon_expand', 0);
if uninformative %the paper's uninformative prior: only the residual variance and serial correlation control priors stay proper
    if getopt(opts, 'smoothing', 0) ~= 0 || getopt(opts, 'impact_prior', 0) ~= 0 || getopt(opts, 'sign_lag', -1) ~= -1 || ...
            getopt(opts, 'prior_iv', 0) ~= 0 || getopt(opts, 'minnesota_lr', 0) ~= 0 || getopt(opts, 'minnesota_lags', 0) ~= 0
        error('BLP:uninformative', 'opts.uninformative=1 sets smoothing=0, impact_prior=0, sign_lag=-1, prior_iv=0, minnesota_lr=0 and minnesota_lags=0. Remove conflicting settings of these options, or set uninformative=0.');
    end
    o.smoothing = 0; o.impact_prior = 0; o.sign_lag = -1; o.prior_iv = 0; o.minnesota_lr = 0; o.minnesota_lags = 0;
end

%% Regimes model only
if regimes
    o.estimate_threshold        = getopt(opts, 'estimate_threshold', true);
    o.logistic_gamma            = getopt(opts, 'logistic_gamma', 3);
    o.threshold_level           = getopt(opts, 'threshold_level', []);
    o.threshold_level_pct       = getopt(opts, 'threshold_level_pct', []);
    o.threshold_prior           = getopt(opts, 'threshold_prior', 'informative');
    o.threshold_prior_center_pct   = getopt(opts, 'threshold_prior_center_pct', []);
    o.threshold_prior_center_value = getopt(opts, 'threshold_prior_center_value', []);
    o.threshold_trim            = getopt(opts, 'threshold_trim', []);
    o.threshold_flat_fallback   = getopt(opts, 'threshold_flat_fallback', false);
    o.a0_beta                   = getopt(opts, 'a0_beta', 100);
    o.b0_beta                   = getopt(opts, 'b0_beta', 100);
    o.beta_center_zero          = getopt(opts, 'beta_center_zero', 0);
    o.threshold_sampler         = getopt(opts, 'threshold_sampler', 'collapsed');
    o.collapsed_ngrid           = getopt(opts, 'collapsed_ngrid', 150);
    o.griddy_ngrid              = getopt(opts, 'griddy_ngrid', 2000);
    o.grid_spacing              = getopt(opts, 'grid_spacing', '');
    o.threshold_prior_space     = getopt(opts, 'threshold_prior_space', 'percentile');
    o.threshold_loglik_horizons = getopt(opts, 'threshold_loglik_horizons', 0);
    o.threshold_loglik_weight   = getopt(opts, 'threshold_loglik_weight', 1);
    o.threshold_lower           = getopt(opts, 'threshold_lower', []);
    o.threshold_upper           = getopt(opts, 'threshold_upper', []);
    o.lambda_regime_diff        = getopt(opts, 'lambda_regime_diff', 4);
    o.regime_diff_intercept     = getopt(opts, 'regime_diff_intercept', false);
    o.proposal_scale            = getopt(opts, 'proposal_scale', 0.00025);
    o.t_nu                      = getopt(opts, 't_nu', 3);
end

%% Internal settings derived by blp_estimate.m (passed on to the core)
if nargin > 2 && ~isempty(internal)
    o.norm_sign     = internal.norm_sign;
    o.l             = internal.l;
    o.n_x           = internal.n_x;
    o.orthogonalize = internal.orthogonalize;
end
end
