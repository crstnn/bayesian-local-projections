function o = blp_defaults(opts, T, internal) %#codegen
%BLP_DEFAULTS  Every BLP setting with its default, in one place.
%
%   o = BLP_DEFAULTS(opts, T)
%   o = BLP_DEFAULTS(opts, T, internal)
%
%   Returns a struct with every setting of blp_estimate.m and
%   BLP_gibbs_linear_core.m: the value in opts where it is given, and the
%   default below otherwise. T is the number of observations (for the default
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
%     controls 0, block_exogenous_controls 0, dummies1 zeros(T,1),
%     dummies2 zeros(T,1), sign_asymmetry false, monthly 0, proxy_first 1,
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
%   Sampler and output
%     N0 25, MM 475, seed [] (none), verbose true, show_progress true,
%     print_every 500
%   Advanced / legacy (not needed for the paper's specifications)
%     scc_origin 'same' ('next' reproduces the pre-November-2026 control
%     with long differences), scc_control 'disturbance' ('projection_error'
%     is the alternative in the paper's footnote), minnesota_lr 0,
%     lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0,
%     lambda_lags 1, horizon_expand 0

if nargin < 1
    opts = struct();
end

%% Catch misspelled or unknown options (MATLAB only)
if coder.target('MATLAB')
    known = {'controls','block_exogenous_controls','dummies1','dummies2', ...
        'sign_asymmetry','monthly','proxy_first','iv','p','h_max','normalize', ...
        'c_level','ld','ps','trend','prior_only','leads', ...
        'neweywest','ac','scc_lags','control_truncation','minnesota_controls', ...
        'lambda_controls','mean_decay','scc_offset', ...
        'smoothing','lambda_smooth','gamma_lr','peak','base', ...
        'minnesota_variance','lambda_var','prior_iv','iv_prior_mean','iv_prior_var', ...
        'impact_prior','lambda_impact','lambda_impact_others','sign_lag','sign_restrictions', ...
        'N0','MM','seed','verbose','show_progress','print_every', ...
        'scc_origin','scc_control','minnesota_lr','lambda_irf','minnesota_lags', ...
        'lambda_lags','horizon_expand', ...
        'norm_sign','l','n_x','orthogonalize'}; %last four: internal, set by blp_estimate.m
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
    p_d = 12;  h_max_d = 60;  gamma_lr_d = 0.999;  peak_d = 18;  base_d = 20;
    mean_decay_d = 0.9;  scc_offset_d = 2;
else
    p_d = 4;   h_max_d = 20;  gamma_lr_d = 0.99;   peak_d = 6;   base_d = 12;
    mean_decay_d = 0.75; scc_offset_d = 0;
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
o.dummies1                 = getopt(opts, 'dummies1', zeros(T,1));
o.dummies2                 = getopt(opts, 'dummies2', zeros(T,1));
o.sign_asymmetry           = getopt(opts, 'sign_asymmetry', false);
o.monthly                  = monthly;
o.proxy_first              = getopt(opts, 'proxy_first', 1);
o.iv                       = getopt(opts, 'iv', 0);
o.p                        = getopt(opts, 'p', p_d);
o.h_max                    = getopt(opts, 'h_max', h_max_d);
o.normalize                = getopt(opts, 'normalize', 0);
o.c_level                  = getopt(opts, 'c_level', c_level_d);
o.ld                       = getopt(opts, 'ld', 0);
o.ps                       = getopt(opts, 'ps', 0);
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
o.sign_lag                 = getopt(opts, 'sign_lag', -1);
o.sign_restrictions        = getopt(opts, 'sign_restrictions', []);
% Sampler and output
o.N0                       = getopt(opts, 'N0', 25);
o.MM                       = getopt(opts, 'MM', 475);
o.seed                     = getopt(opts, 'seed', []);
o.verbose                  = getopt(opts, 'verbose', true);
o.show_progress            = getopt(opts, 'show_progress', true);
o.print_every              = getopt(opts, 'print_every', 500);
% Advanced / legacy
o.scc_origin               = getopt(opts, 'scc_origin', 'same');
o.scc_control              = getopt(opts, 'scc_control', 'disturbance');
o.minnesota_lr             = getopt(opts, 'minnesota_lr', 0);
o.lambda_irf               = getopt(opts, 'lambda_irf', 30);
o.minnesota_lags           = getopt(opts, 'minnesota_lags', 0);
o.lambda_lags              = getopt(opts, 'lambda_lags', 1);
o.horizon_expand           = getopt(opts, 'horizon_expand', 0);

%% Internal settings derived by blp_estimate.m (passed on to the core)
if nargin > 2
    o.norm_sign     = internal.norm_sign;
    o.l             = internal.l;
    o.n_x           = internal.n_x;
    o.orthogonalize = internal.orthogonalize;
end
end
