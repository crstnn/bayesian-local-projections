function est = blp_regimes_estimate(endogenous_variables, shock, transition_variable, opts)
%BLP_REGIMES_ESTIMATE  Smooth-transition regime-switching Bayesian Local
%   Projections (BLP), with classical state-dependent LP for comparison.
%
%   est = BLP_REGIMES_ESTIMATE(endogenous_variables, shock, transition_variable, opts)
%
%   Everything BLP_Gibbs_regimes_NZ_run.m computes, as one function: the
%   classical LP by regime (at the calibrated threshold and, once estimated,
%   at the estimated one), the BLP Gibbs sampler with the threshold estimated
%   by the partially collapsed Griddy Gibbs step (BLP_gibbs_regimes_core.m),
%   the optional normalization, posterior moments, the threshold estimate,
%   counterfactual paths without the shocks, and the serial-correlation
%   diagnostics. It draws nothing and writes no files (see
%   blp_regimes_plot.m and blp_regimes_report.m).
%
%   If you use this BLP method and code, please cite "Diminishing Monetary
%   Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by
%   Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming).
%
%   Inputs
%     endogenous_variables  T x N response variables; the first is the
%                           variable the shock proxies for (e.g., the OCR)
%     shock                 T x 1 shock series (split into positive and
%                           negative parts here when opts.sign_asymmetry)
%     transition_variable   T x 1 transition variable z_t in its original
%                           units (e.g., cyclical debt); standardized here.
%                           Regime 0 ("fiscal contraction" in the paper) is
%                           low z_t, below the threshold
%     opts                  struct of settings. Every field is optional; an
%                           omitted field takes its default. All settings
%                           and defaults are listed in blp_defaults.m (model
%                           'regimes'); see BLP_Gibbs_regimes_NZ_run.m for
%                           what each one does. A misspelled option name
%                           stops with an error.
%
%   Output (struct est), among others
%     irfs, irfs_lower, irfs_upper        classical LP by regime at the
%                                         calibrated threshold,
%                                         (h_max+1) x (2*k*N): for each
%                                         variable, k regime-0 columns then
%                                         k regime-1 columns
%     irfs_bayes_threshold(_lower/_upper) the same at the estimated threshold
%     Bayes_irfs, Bayes_ses, Bayes_irfs_lower, Bayes_irfs_upper   BLP
%     irfmm, irfdiffmm, thresholdmm       draws
%     posterior_moments                   moments_fcn of the IRF (and
%                                         change-in-IRF) draws, with the
%                                         threshold draws last, as in
%                                         results.txt
%     threshold_level_bayes, threshold_sd, threshold_prctile,
%     threshold_original_units            threshold estimate
%     threshold_grid, threshold_grid_prctile, threshold_post_density,
%     threshold_prior_density             posterior and prior of the
%                                         threshold on the grid of
%                                         candidates (original units)
%     threshold_at_bound, threshold_bound_mass   pile-up check: posterior
%                                         probability within 2.5
%                                         percentile points of each end
%                                         of the threshold's range
%     irfs_diff_regimes(_lower/_upper/_ses)  BLP IRF differences across
%                                         regimes (regime 0 minus regime
%                                         1), (h_max+1) x (k*N)
%     regime_weights_bayes, regime_weights   weight on regime 0 over time
%                                         at the estimated (or imposed)
%                                         and at the imposed threshold
%     threshold_sd_original, threshold_level_fixed_original   in the
%                                         transition variable's units
%     threshold_few_obs                   true if the estimate leaves
%                                         fewer than 10% of observations
%                                         in one regime
%     threshold_fallback, flat            true if the flat prior piled up
%                                         at an end of its range and the
%                                         results are from the informative
%                                         prior instead
%                                         (threshold_flat_fallback); flat
%                                         then holds the flat-prior
%                                         threshold results
%     counterfact_mean/_lower/_upper      T x N paths without the shocks
%     corrmm, corr2mm, corr5mm, corrhmm, sc_orders, avg_corrhmm,
%     avg_corrmm, avg_corr2mm             serial-correlation diagnostics
%     opts                                every setting used

if nargin < 4
    opts = struct();
end
endogenous_variables_in = endogenous_variables; shock_in = shock; %as given, for the informative-prior fallback
T = size(endogenous_variables,1);
o = blp_defaults(opts, T, [], 'regimes'); %every setting, with the defaults for any not given (see blp_defaults.m)

if ~isempty(o.seed)
    rng(o.seed); %fix seed for replicability
end

%% DATA
controls                 = o.controls;
block_exogenous_controls = o.block_exogenous_controls;

shock_series = shock;
coder.varsize('shock_series', [Inf 2], [1 1]);
coder.varsize('norm_sign', [2 1], [1 0]);
norm_sign = 1; %1 normalizes as a contractionary monetary policy shock
shock_series_positive = shock_series.*(shock_series>0);
shock_series_negative = shock_series.*(shock_series<0);
sign_asymmetry = o.sign_asymmetry;
if sign_asymmetry
    norm_sign = [1;-1]; %multiplies second shock by -1 to normalize as an expansionary shock
    shock_series = [norm_sign(1)*shock_series_positive,norm_sign(2)*shock_series_negative]; %considers both shock series jointly
end

N = size(endogenous_variables,2); %number of endogenous variables
[dummies_all, dummy_eq] = dummy_setup_fcn(o.dummies, o.dummy_equations, o.dummies1, o.dummies2, T, N); %dummies and the equations they enter (see dummy_setup_fcn.m)
k = size(shock_series,2); %number of shocks series

%% TRANSITION VARIABLE AND THRESHOLD
regime_indicator = transition_variable(:);
sigma_indicator = std(regime_indicator);
regime_indicator = regime_indicator/sigma_indicator; %standardized
zero_prctile = sum(regime_indicator<0)/length(regime_indicator);

%Threshold settings. Values (threshold_level, threshold_prior_center_value,
%threshold_lower, threshold_upper) are in the transition variable's
%original units; percentiles (threshold_level_pct,
%threshold_prior_center_pct, threshold_trim) are in percent. The sampler
%works with the standardized transition variable (divided by its standard
%deviation, not demeaned), so values are converted here.
T_z = length(regime_indicator);
tol_z = 1/T_z; %tolerance for checking a value's percentile (share of observations below it) against 10%-90%
threshold_prior = lower(o.threshold_prior);
if ~any(strcmp(threshold_prior, {'informative','flat'}))
    error('opts.threshold_prior must be ''informative'' or ''flat''.');
end
threshold_trim = o.threshold_trim; %percent trimmed at each end of the threshold's range
if isempty(threshold_trim)
    if strcmp(threshold_prior, 'flat'), threshold_trim = 10; else, threshold_trim = 0; end
end
if threshold_trim < 0 || threshold_trim >= 50
    error('opts.threshold_trim must be between 0 and 50 (percent of observations trimmed at each end, e.g. 10).');
end
if isempty(o.threshold_lower)
    if threshold_trim == 0, threshold_lower = min(regime_indicator); else, threshold_lower = prctile(regime_indicator,threshold_trim); end
else
    threshold_lower = o.threshold_lower(1)/sigma_indicator; %original units -> standardized
end
if isempty(o.threshold_upper)
    if threshold_trim == 0, threshold_upper = max(regime_indicator); else, threshold_upper = prctile(regime_indicator,100-threshold_trim); end
else
    threshold_upper = o.threshold_upper(1)/sigma_indicator;
end

estimate_threshold = o.estimate_threshold;
a0_beta = o.a0_beta;
b0_beta = o.b0_beta;

%Prior on the threshold (when estimated): 'informative' (Beta prior on its
%percentile, concentration a0_beta+b0_beta = 200, centred at
%threshold_prior_center_value or threshold_prior_center_pct, or else at the
%percentile of zero if beta_center_zero = 1, or else at
%a0_beta/(a0_beta+b0_beta), i.e., the median by default) or 'flat' (between
%trimming bounds, 10% at each end by default)
prior_center = []; %percentile (share) at which the informative prior is centred
if strcmp(threshold_prior, 'flat')
    a0_beta = 1; b0_beta = 1; %flat between threshold_lower and threshold_upper
    if estimate_threshold && (~isempty(o.threshold_prior_center_pct) || ~isempty(o.threshold_prior_center_value))
        warning('BLP:thresholdPrior', 'threshold_prior_center_pct/_value are ignored with threshold_prior = ''flat''.');
    end
else
    if ~isempty(o.threshold_prior_center_pct) && ~isempty(o.threshold_prior_center_value)
        error('Set only one of opts.threshold_prior_center_pct and opts.threshold_prior_center_value.');
    end
    if ~isempty(o.threshold_prior_center_pct)
        if o.threshold_prior_center_pct(1) < 10 || o.threshold_prior_center_pct(1) > 90
            error('opts.threshold_prior_center_pct must be between 10 and 90 (a percentile, in percent: e.g. 50 for the median).');
        end
        prior_center = o.threshold_prior_center_pct(1)/100;
    elseif ~isempty(o.threshold_prior_center_value)
        prior_center = sum(transition_variable(:) < o.threshold_prior_center_value(1))/T_z; %percentile of this value (original units)
        if prior_center(1) < 0.1-tol_z || prior_center(1) > 0.9+tol_z
            error('opts.threshold_prior_center_value (%g) is at the %.1fth percentile of the transition variable; the prior must be centred between the 10th and 90th percentiles.', o.threshold_prior_center_value(1), 100*prior_center(1));
        end
    elseif o.beta_center_zero == 1
        prior_center = zero_prctile; %percentile where the transition variable equals 0 (paper's baseline)
    else
        prior_center = a0_beta/(a0_beta+b0_beta); %the median with the default a0_beta = b0_beta = 100
    end
    if estimate_threshold && (prior_center(1) < 0.1-tol_z || prior_center(1) > 0.9+tol_z)
        error('The threshold prior must be centred between the 10th and 90th percentiles of the transition variable (here the %.1fth). Choose another centre, or use threshold_prior = ''flat''.', 100*prior_center(1));
    end
    concentration = a0_beta+b0_beta;
    a0_beta = prior_center(1)*concentration;
    b0_beta = concentration-a0_beta;
end

%Imposed (calibrated) threshold: used as the threshold when it is not
%estimated, for the classical LP comparison, and as the starting value when
%it is estimated. A value (original units) or a percentile (percent); if
%neither is set, the prior's centre (estimated) or the median (imposed)
if ~isempty(o.threshold_level) && ~isempty(o.threshold_level_pct)
    error('Set only one of opts.threshold_level (a value, original units) and opts.threshold_level_pct (a percentile, percent).');
end
if ~isempty(o.threshold_level_pct)
    if ~estimate_threshold && (o.threshold_level_pct(1) < 10 || o.threshold_level_pct(1) > 90)
        error('opts.threshold_level_pct must be between 10 and 90 (percent), so that each regime has at least 10 percent of the observations.');
    end
    threshold_level = prctile(regime_indicator, o.threshold_level_pct(1)); %e.g., 20 for the business cycle
elseif ~isempty(o.threshold_level)
    threshold_level = o.threshold_level(1)/sigma_indicator; %original units -> standardized (0 stays 0)
    share_below = sum(regime_indicator < threshold_level)/T_z;
    if ~estimate_threshold && (share_below < 0.1-tol_z || share_below > 0.9+tol_z)
        error('opts.threshold_level (%g) is at the %.1fth percentile of the transition variable; an imposed threshold must be between the 10th and 90th percentiles.', o.threshold_level(1), 100*share_below);
    end
elseif estimate_threshold && ~isempty(prior_center)
    threshold_level = prctile(regime_indicator, 100*prior_center(1)); %start at the prior's centre
else
    threshold_level = prctile(regime_indicator, 50); %median
end
logistic_gamma = o.logistic_gamma;
logistic_gamma_fixed = logistic_gamma;
threshold_level_fixed = threshold_level;

%% GLOBAL SETTINGS
p = o.p;
h_max = o.h_max;
%Each dummy must be nonzero in the sample of every horizon's regression
%(observations p+1+h to T); otherwise its column is all zeros there
if ~isempty(dummies_all) && T >= p+1+h_max && ~all(any(dummies_all(p+1+h_max:T,:) ~= 0, 1))
    error('Each dummy (outlier date) must fall in the sample used at every horizon: at least p+h_max+1 = %d observations after the start of the sample.', p+h_max+1);
end
normalize = o.normalize;
if normalize && ~o.proxy_first
    error('normalize=1 requires proxy_first=1 (IRFs are normalized by the impact on the first, proxied response variable).');
end
c_level = o.c_level;
ld = o.ld;
ps = o.ps;
trend = o.trend;
if ps == 1 && ld ~= 1
    error('ps=1 (Piger-Stockwell specification) requires ld=1: with ld=0 the response variable''s own lag is dropped from the regression entirely under ps=1. Set ld=1, or use ps=0.');
end
prior_only = o.prior_only;
smoothing = o.smoothing;
if prior_only && o.smoothing == 0 && o.minnesota_lr == 0
    error('BLP:priorOnlyFlat', 'prior_only=1 needs a proper prior on the impulse responses: with smoothing=0 (e.g., uninformative=1) and minnesota_lr=0, the responses beyond impact have an essentially flat prior (variance 1e10 times the residual variance), so simulated prior bands are meaningless. Use the shape prior (smoothing=1) to simulate from the prior.');
end


%% AUTOCORRELATION CORRECTION
neweywest = o.neweywest;
leads = o.leads;
if leads==-1
    [~,shock_series_resids]=ARp_fcn(shock_series,p,zeros(T,0),false(size(shock_series,2),0),0); %no dummies (empty arrays rather than 0, 0 so MATLAB Coder sees consistent types)
    shock_series=shock_series_resids;
end

%% Classical LP using OLS, at the calibrated threshold
[irfs, ses, ~] = CLP_logistic_smoothing_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,dummies_all,dummy_eq,norm_sign,regime_indicator,logistic_gamma,threshold_level,h_max,p,neweywest,ld,leads,ps,trend);
if normalize == 1 %rescale irfs to be for unit shock in terms of impact on the first (proxied) variable, noting SE for its contemporaneous impact is zero
    [irfs, ses] = normalize_lp(irfs, ses, k, N, norm_sign);
end
irfs_lower=irfs-norminv(1-(1-c_level)/2)*ses;
irfs_upper=irfs+norminv(1-(1-c_level)/2)*ses;
h_max_ols = h_max;

%% Bayesian LP using Gibbs -- via BLP_gibbs_regimes_core.m
copts = blp_defaults(opts, T, struct('norm_sign', norm_sign, 'l', k, 'n_x', 0, 'orthogonalize', 1), 'regimes');
copts.threshold_level = threshold_level; %calibrated threshold: for the classical-LP initial values and as the starting value
if estimate_threshold
    copts.threshold_level = min(max(threshold_level, threshold_lower), threshold_upper); %starting value inside the threshold's range
end
copts.threshold_lower = threshold_lower;
copts.threshold_upper = threshold_upper;
copts.a0_beta = a0_beta;
copts.b0_beta = b0_beta;

result = BLP_gibbs_regimes_core(endogenous_variables, shock_series, regime_indicator, copts);

irfmm       = result.irfmm;
irfdiffmm   = result.irfdiffmm;
corrmm      = result.corrmm;
corr5mm     = result.corr5mm;
corr2mm     = result.corr2mm;
corrhmm     = result.corrhmm;
thresholdmm = result.thresholdmm;
sc_orders   = result.sc_orders;
MM = size(irfmm,1);

if estimate_threshold
    pm_threshold = moments_fcn(thresholdmm,c_level);
    threshold_level_bayes = pm_threshold(end,1); %just threshold estimation, with fixed smoothing parameter
else
    threshold_level_bayes = threshold_level; %threshold is fixed, not estimated
end
logistic_gamma_bayes = logistic_gamma_fixed;

%% Counterfactual paths without the shocks (unnormalized draws), for every variable
%Handles k==1 or k==2 (the k==2 case subtracts both shock contributions)
F_0 = exp(-logistic_gamma_bayes*(regime_indicator-threshold_level_bayes));
F_0 = F_0./(1+F_0);
counterfact_draws = zeros(T,MM,N);
for g=1:MM
    Bayes_irfs_g=zeros(2*k*N,h_max+1);
    for h=0:h_max
        Bayes_irfs_g(:,h+1) = irfmm(g,2*k*N*h+1:2*k*N*h+2*k*N)';
    end
    Bayes_irfs_g = Bayes_irfs_g';
    for i=1:N
        y_counterfact=endogenous_variables(:,i);
        for t=h_max+1:T
            if k==1
            y_counterfact(t)=endogenous_variables(t,i)-(Bayes_irfs_g(:,2*k*(i-1)+2)+flipud(F_0(t-h_max:t)).*(Bayes_irfs_g(:,2*k*(i-1)+1)-Bayes_irfs_g(:,2*k*(i-1)+2)))'*flipud(shock_series(t-h_max:t,1));
            else
            y_counterfact(t)=endogenous_variables(t,i)-(Bayes_irfs_g(:,2*k*(i-1)+3)+flipud(F_0(t-h_max:t)).*(Bayes_irfs_g(:,2*k*(i-1)+1)-Bayes_irfs_g(:,2*k*(i-1)+3)))'*flipud(shock_series(t-h_max:t,1))-(Bayes_irfs_g(:,2*k*(i-1)+4)+flipud(F_0(t-h_max:t)).*(Bayes_irfs_g(:,2*k*(i-1)+2)-Bayes_irfs_g(:,2*k*(i-1)+4)))'*flipud(shock_series(t-h_max:t,2));
            end
        end
        counterfact_draws(:,g,i)=y_counterfact;
    end
end
counterfact_mean = zeros(T,N); counterfact_lower = zeros(T,N); counterfact_upper = zeros(T,N);
for i=1:N
    pm_cf = moments_fcn(counterfact_draws(:,:,i)',c_level);
    counterfact_mean(:,i)  = pm_cf(:,1);
    counterfact_lower(:,i) = pm_cf(:,4);
    counterfact_upper(:,i) = pm_cf(:,5);
end

%% Normalization of the draws
if normalize == 1 %rescale irfs to be for unit shock in terms of impact on the first variable
normalize_factor=[];
for i=1:2*k
    normalize_factor=[normalize_factor,mean(irfmm(:,i))]; %normalize with posterior mean to get identical results to OLS given diffuse/improper priors
end
for h=0:h_max
    for j=1:N
        for i=1:k
            irfmm(:,h*N*2*k+(j-1)*2*k+i)=norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+i)./normalize_factor(:,i);
            irfmm(:,h*N*2*k+(j-1)*2*k+k+i)=norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+k+i)./normalize_factor(:,k+i);
            if smoothing == 1
            irfdiffmm(:,h*N*2*k+(j-1)*2*k+i)=norm_sign(i)*irfdiffmm(:,h*N*2*k+(j-1)*2*k+i)./normalize_factor(:,i);
            irfdiffmm(:,h*N*2*k+(j-1)*2*k+k+i)=norm_sign(i)*irfdiffmm(:,h*N*2*k+(j-1)*2*k+k+i)./normalize_factor(:,k+i);
            end
        end
    end
end
    for i=1:k
        irfmm(:,i)=norm_sign(i).*ones(size(irfmm,1),1);
        irfmm(:,k+i)=norm_sign(i).*ones(size(irfmm,1),1);
        if smoothing == 1
        irfdiffmm(:,i)=norm_sign(i).*ones(size(irfmm,1),1);
        irfdiffmm(:,k+i)=norm_sign(i).*ones(size(irfmm,1),1);
        end
    end
end

%% Posterior moments: IRFs, changes in IRFs (with smoothing), then the threshold
fnl_mat = irfmm;
if smoothing == 1
    fnl_mat = [fnl_mat, irfdiffmm];
end
fnl_mat = [fnl_mat, thresholdmm]; %thresholdmm is empty when the threshold is fixed
posterior_moments = moments_fcn(fnl_mat,c_level);

threshold_sd = NaN;
threshold_prctile = sum(regime_indicator<threshold_level_bayes)/length(regime_indicator);
if estimate_threshold
    threshold_level_bayes = posterior_moments(end,1);
    threshold_sd = posterior_moments(end,2);
    threshold_prctile = sum(regime_indicator<threshold_level_bayes)/length(regime_indicator);
end
threshold_original_units = threshold_level_bayes*sigma_indicator; %threshold for the original (pre-standardized) transition variable

%% Classical LP at the estimated (posterior-mean) threshold
irfs_bayes_threshold = irfs; irfs_bayes_threshold_lower = irfs_lower; irfs_bayes_threshold_upper = irfs_upper;
if estimate_threshold
    [irfs_bayes_threshold, ses_bayes_threshold, ~] = CLP_logistic_smoothing_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,dummies_all,dummy_eq,norm_sign,regime_indicator,logistic_gamma_bayes,threshold_level_bayes,h_max_ols,p,neweywest,ld,leads,ps,trend);
    if normalize == 1
        [irfs_bayes_threshold, ses_bayes_threshold] = normalize_lp(irfs_bayes_threshold, ses_bayes_threshold, k, N, norm_sign);
    end
    irfs_bayes_threshold_lower=irfs_bayes_threshold-norminv(1-(1-c_level)/2)*ses_bayes_threshold;
    irfs_bayes_threshold_upper=irfs_bayes_threshold+norminv(1-(1-c_level)/2)*ses_bayes_threshold;
end

%% BLP results in the same format as classical LP: (h_max+1) x (2*k*N)
w = 2*k*N;
Bayes_irfs = zeros(h_max+1,w); Bayes_ses = zeros(h_max+1,w);
Bayes_irfs_lower = zeros(h_max+1,w); Bayes_irfs_upper = zeros(h_max+1,w);
for h=0:h_max
    rows = w*h+1:w*h+w;
    Bayes_irfs(h+1,:)       = posterior_moments(rows,1)';
    Bayes_ses(h+1,:)        = posterior_moments(rows,2)';
    Bayes_irfs_lower(h+1,:) = posterior_moments(rows,4)';
    Bayes_irfs_upper(h+1,:) = posterior_moments(rows,5)';
end

%% Threshold posterior and prior on the grid of candidate thresholds, and a check for pile-up at the bounds
%Densities over the threshold's percentile in the transition variable
%(interpolated between the sorted data, 0 to 1): the posterior from the grid
%probabilities averaged over draws (Rao-Blackwellized); the prior is the
%Beta density (uniform for threshold_prior = 'flat') on the percentile,
%truncated to the threshold's range, or, for threshold_prior_space =
%'level', the prior as used in that case. Also in the transition variable's
%original units (threshold_grid, threshold_post_density,
%threshold_prior_density).
threshold_prior_space = o.threshold_prior_space;
threshold_grid = zeros(0,1); threshold_grid_p = zeros(0,1); threshold_grid_prctile = zeros(0,1);
threshold_post_density = zeros(0,1); threshold_prior_density = zeros(0,1);
threshold_post_density_p = zeros(0,1); threshold_prior_density_p = zeros(0,1); threshold_prior_p = zeros(0,1); threshold_prior_p_density = zeros(0,1);
coder.varsize('threshold_grid','threshold_grid_p','threshold_grid_prctile','threshold_post_density','threshold_prior_density', ...
    'threshold_post_density_p','threshold_prior_density_p','threshold_prior_p','threshold_prior_p_density',[Inf 1],[1 0]); %MATLAB Coder: columns
threshold_bound_mass = [NaN NaN]; threshold_at_bound = false;
if estimate_threshold && ~isempty(result.threshold_grid)
    g = result.threshold_grid(:); wdt = result.threshold_grid_width(:); prob = result.threshold_grid_prob(:);
    threshold_grid = g*sigma_indicator; %original units
    threshold_grid_prctile = zeros(numel(g),1); %empirical percentile (share of observations below), as for threshold_prctile
    for gi = 1:numel(g)
        threshold_grid_prctile(gi) = sum(regime_indicator<g(gi))/length(regime_indicator);
    end
    threshold_grid_p = result.threshold_grid_p(:);
    if isempty(threshold_grid_p)
        threshold_grid_p = prctile_interp_fcn(regime_indicator, g);
    end
    pw = halfwidth(threshold_grid_p);
    wdt_orig = wdt*sigma_indicator;
    if strcmp(threshold_prior_space, 'percentile')
        prior_mass = dist_beta(threshold_grid_p, a0_beta, b0_beta).*pw;
    else
        prior_mass = dist_beta(threshold_grid_prctile, a0_beta, b0_beta).*wdt;
    end
    prior_mass(~isfinite(prior_mass)) = 0; prior_mass = prior_mass/sum(prior_mass);
    threshold_post_density_p  = prob./pw;
    threshold_prior_density_p = prior_mass./pw;
    threshold_post_density  = prob./wdt_orig;
    threshold_prior_density = prior_mass./wdt_orig;
    %smooth prior on the percentile for the figure (as on the grid for 'level')
    if strcmp(threshold_prior_space, 'percentile')
        threshold_prior_p = linspace(min(threshold_grid_p), max(threshold_grid_p), 400)';
        pdp = dist_beta(threshold_prior_p, a0_beta, b0_beta); pdp(~isfinite(pdp)) = 0;
        threshold_prior_p_density = pdp/sum(pdp.*halfwidth(threshold_prior_p)); %truncated to the threshold's range
    else
        threshold_prior_p = threshold_grid_p; threshold_prior_p_density = threshold_prior_density_p;
    end
    %Pile-up check: posterior probability within 2.5 percentile points of
    %either end of the threshold's range, flagged above 25% (or if the
    %posterior mean is that close to an end)
    edge = 0.025;
    p_lo = min(threshold_grid_p); p_hi = max(threshold_grid_p);
    threshold_bound_mass = [sum(prob(threshold_grid_p <= p_lo+edge)), sum(prob(threshold_grid_p >= p_hi-edge))];
    p_mean = sum(prob.*threshold_grid_p);
    threshold_at_bound = any(threshold_bound_mass > 0.25) || p_mean <= p_lo+edge || p_mean >= p_hi-edge;
    if threshold_at_bound && ~(strcmp(threshold_prior, 'flat') && o.threshold_flat_fallback)
        warning('BLP:thresholdAtBound', ['The threshold estimate piles up at an end of its range (posterior probability within 2.5 ', ...
            'percentile points of the lower/upper end: %.2f/%.2f; estimate at the %.1fth percentile). In small samples this ', ...
            'usually means a regime with very few observations fits too closely. Consider re-estimating with ', ...
            'threshold_prior = ''informative'' and a prior mean (threshold_prior_center_pct or threshold_prior_center_value).'], ...
            threshold_bound_mass(1), threshold_bound_mass(2), 100*threshold_prctile);
    end
end
threshold_few_obs = estimate_threshold && (threshold_prctile < 0.10 || threshold_prctile > 0.90);
if threshold_few_obs && ~threshold_at_bound
    warning('BLP:thresholdFewObs', ['The threshold estimate (%.1fth percentile) leaves fewer than 10%% of observations in one regime, ', ...
        'so that regime''s responses rest on very few observations. Check the threshold''s posterior against its prior.'], 100*threshold_prctile);
end

%% Differences in IRFs across regimes (regime 0 minus regime 1) and regime weights
%Regime-difference IRFs for each shock, from the (normalized) draws, as in
%the figures: irfs_diff_regimes (h_max+1) x (k*N), for each variable the k
%shocks' differences; with _lower/_upper (equal-tailed bands at c_level) and
%_ses. Regime weights over time: weight on regime 0 (low transition
%variable) at the estimated threshold (regime_weights_bayes; equal to the
%imposed threshold's weights when the threshold is fixed) and at the
%imposed/calibrated threshold (regime_weights).
irfmm_regdiff = zeros(MM, (h_max+1)*N*k);
col = 0;
for h = 0:h_max
    for j = 1:N
        for i = 1:k
            col = col+1;
            irfmm_regdiff(:,col) = norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+i) - norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+k+i);
        end
    end
end
pm_regdiff = moments_fcn(irfmm_regdiff, c_level);
irfs_diff_regimes = reshape(pm_regdiff(:,1), k*N, h_max+1)';
irfs_diff_regimes_ses = reshape(pm_regdiff(:,2), k*N, h_max+1)';
irfs_diff_regimes_lower = reshape(pm_regdiff(:,4), k*N, h_max+1)';
irfs_diff_regimes_upper = reshape(pm_regdiff(:,5), k*N, h_max+1)';
regime_weights = exp(-logistic_gamma_fixed*(regime_indicator-threshold_level_fixed))./(1+exp(-logistic_gamma_fixed*(regime_indicator-threshold_level_fixed)));
regime_weights_bayes = exp(-logistic_gamma_bayes*(regime_indicator-threshold_level_bayes))./(1+exp(-logistic_gamma_bayes*(regime_indicator-threshold_level_bayes)));

%% Serial-correlation summaries
L_sc = sc_orders(2) - 1; %number of lagged previous-horizon disturbances used
avg_corrhmm = mean_omitnan(corrhmm); %average absolute value of sample correlations of errors across variables for each horizon
avg_corrmm  = mean_omitnan(corrmm); %average first-order serial correlation across all variables and horizons
avg_corr2mm = mean_omitnan(corr2mm(:,(L_sc+1)*N+1:end)); %order-(L+1) serial correlation averaged over all variables and horizons h>=L+1 (second order, h>=2, in the baseline)

est = struct();
est.irfs = irfs; est.ses = ses; est.irfs_lower = irfs_lower; est.irfs_upper = irfs_upper;
est.irfs_bayes_threshold = irfs_bayes_threshold;
est.irfs_bayes_threshold_lower = irfs_bayes_threshold_lower;
est.irfs_bayes_threshold_upper = irfs_bayes_threshold_upper;
est.Bayes_irfs = Bayes_irfs; est.Bayes_ses = Bayes_ses;
est.Bayes_irfs_lower = Bayes_irfs_lower; est.Bayes_irfs_upper = Bayes_irfs_upper;
est.posterior_moments = posterior_moments;
est.irfmm = irfmm; est.irfdiffmm = irfdiffmm; est.thresholdmm = thresholdmm;
est.thresholdmm_all = result.thresholdmm_all;
est.threshold_level_bayes = threshold_level_bayes; est.threshold_sd = threshold_sd;
est.threshold_prctile = threshold_prctile; est.threshold_original_units = threshold_original_units;
est.threshold_level_fixed = threshold_level_fixed; est.logistic_gamma_fixed = logistic_gamma_fixed;
est.logistic_gamma_bayes = logistic_gamma_bayes;
est.threshold_lower = threshold_lower; est.threshold_upper = threshold_upper;
est.zero_prctile = zero_prctile; est.sigma_indicator = sigma_indicator;
est.a0_beta = a0_beta; est.b0_beta = b0_beta;
est.threshold_prior = threshold_prior; est.threshold_prior_center = prior_center; est.threshold_trim = threshold_trim;
est.threshold_grid = threshold_grid; est.threshold_grid_prctile = threshold_grid_prctile;
est.threshold_prior_space = threshold_prior_space; est.threshold_grid_p = threshold_grid_p;
est.threshold_post_density_p = threshold_post_density_p; est.threshold_prior_density_p = threshold_prior_density_p;
est.threshold_prior_p = threshold_prior_p; est.threshold_prior_p_density = threshold_prior_p_density;
est.threshold_post_density = threshold_post_density; est.threshold_prior_density = threshold_prior_density;
est.threshold_bound_mass = threshold_bound_mass; est.threshold_at_bound = threshold_at_bound;
est.threshold_few_obs = threshold_few_obs;
est.irfs_diff_regimes = irfs_diff_regimes; est.irfs_diff_regimes_ses = irfs_diff_regimes_ses;
est.irfs_diff_regimes_lower = irfs_diff_regimes_lower; est.irfs_diff_regimes_upper = irfs_diff_regimes_upper;
est.regime_weights = regime_weights; est.regime_weights_bayes = regime_weights_bayes;
est.threshold_level_fixed_original = threshold_level_fixed*sigma_indicator;
est.threshold_sd_original = threshold_sd*sigma_indicator;
if estimate_threshold && ~isempty(result.threshold_grid), est.threshold_grid_prob = result.threshold_grid_prob; else, est.threshold_grid_prob = []; end
est.threshold_fallback = false; est.flat = [];
est.regime_indicator = regime_indicator; %standardized
est.counterfact_mean = counterfact_mean; est.counterfact_lower = counterfact_lower; est.counterfact_upper = counterfact_upper;
est.corrmm = corrmm; est.corr2mm = corr2mm; est.corr5mm = corr5mm; est.corrhmm = corrhmm;
est.sc_orders = sc_orders; est.avg_corrhmm = avg_corrhmm; est.avg_corrmm = avg_corrmm; est.avg_corr2mm = avg_corr2mm;
est.endogenous_variables = endogenous_variables; est.shock_series = shock_series;
est.N = N; est.k = k; est.T = T; est.h_max = h_max; est.c_level = c_level; est.norm_sign = norm_sign;
est.estimate_threshold = estimate_threshold; est.prior_only = prior_only; est.smoothing = smoothing;
est.sign_lag = o.sign_lag;
est.accept = result.accept;
est.opts = copts;
est.opts.threshold_level = threshold_level_fixed*sigma_indicator; %settings as used, in original units
est.opts.threshold_lower = threshold_lower*sigma_indicator;
est.opts.threshold_upper = threshold_upper*sigma_indicator;

%Flat prior piled up at an end of its range: re-estimate with the informative
%prior (same seed and settings otherwise), keeping the flat-prior threshold
%results in est.flat
if estimate_threshold && strcmp(threshold_prior, 'flat') && threshold_at_bound && o.threshold_flat_fallback
    warning('BLP:thresholdFallback', ['With the flat prior, the threshold estimate piles up at an end of its range (posterior ', ...
        'probability within 2.5 percentile points of the lower/upper end: %.2f/%.2f; estimate at the %.1fth percentile). ', ...
        'Re-estimating with threshold_prior = ''informative'' (set threshold_flat_fallback = false to keep the flat-prior results).'], ...
        threshold_bound_mass(1), threshold_bound_mass(2), 100*threshold_prctile);
    flat = struct('threshold_level_bayes', threshold_level_bayes, 'threshold_sd', threshold_sd, ...
        'threshold_prctile', threshold_prctile, 'threshold_original_units', threshold_original_units, ...
        'threshold_lower', threshold_lower, 'threshold_upper', threshold_upper, 'threshold_trim', threshold_trim, ...
        'threshold_grid', threshold_grid, 'threshold_grid_prctile', threshold_grid_prctile, ...
        'threshold_post_density', threshold_post_density, 'threshold_prior_density', threshold_prior_density, ...
        'threshold_bound_mass', threshold_bound_mass, 'threshold_prior', threshold_prior, 'threshold_prior_center', [], ...
        'a0_beta', a0_beta, 'b0_beta', b0_beta, 'threshold_prior_space', threshold_prior_space, 'threshold_grid_p', threshold_grid_p, ...
        'threshold_post_density_p', threshold_post_density_p, 'threshold_prior_p', threshold_prior_p, ...
        'threshold_prior_p_density', threshold_prior_p_density);
    opts_inf = opts;
    opts_inf.threshold_prior = 'informative';
    opts_inf.threshold_trim = []; %full range, as for the informative prior
    est = blp_regimes_estimate(endogenous_variables_in, shock_in, transition_variable, opts_inf);
    est.threshold_fallback = true;
    est.flat = flat;
end
end

function [irfs, ses] = normalize_lp(irfs, ses, k, N, norm_sign)
%NORMALIZE_LP  Classical LP IRFs for a unit shock in terms of the impact on
%   the first variable in each regime (the run script's code, unchanged)
normalize_factor=[];
for i=1:2*k
    normalize_factor=[normalize_factor;irfs(1,i)];
end
for j=1:N
    for i=1:k
            irfs(:,(j-1)*2*k+i)=norm_sign(i)*irfs(:,(j-1)*2*k+i)./normalize_factor(i);
            irfs(:,(j-1)*2*k+k+i)=norm_sign(i)*irfs(:,(j-1)*2*k+k+i)./normalize_factor(k+i);
            ses(:,(j-1)*2*k+i)=ses(:,(j-1)*2*k+i)./abs(normalize_factor(i));
            ses(:,(j-1)*2*k+k+i)=ses(:,(j-1)*2*k+k+i)./abs(normalize_factor(k+i));
            ses(1,i)=0;
            ses(1,k+i)=0;
    end
end
end

function w = halfwidth(x)
%HALFWIDTH  Width of the interval each point of an increasing grid stands
%   for (half the distance to each neighbour)
x = x(:); w = zeros(size(x));
if numel(x) < 2, w(:) = 1; return, end
w(2:end-1) = (x(3:end)-x(1:end-2))/2;
w(1) = (x(2)-x(1))/2; w(end) = (x(end)-x(end-1))/2;
end

function m = mean_omitnan(X)
%MEAN_OMITNAN  mean(mean(X)) when X has no NaN; otherwise the mean of the
%   non-NaN entries. NaN if every entry is NaN or X is empty.
if ~any(isnan(X(:)))
    m = mean(mean(X));
else
    x = X(:);
    x = x(~isnan(x));
    if isempty(x)
        m = NaN;
    else
        m = mean(x);
    end
end
end
