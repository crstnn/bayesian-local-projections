function est = blp_estimate(endogenous_variables, shock, opts) %#codegen
%BLP_ESTIMATE  Bayesian Local Projections (BLP) with classical LP for comparison.
%
%   est = BLP_ESTIMATE(endogenous_variables, shock, opts)
%
%   Everything BLP_Gibbs_linear_NZ_run.m computes, as one function: the
%   classical LP, the BLP Gibbs sampler (BLP_gibbs_linear_core.m), the
%   optional normalization, the posterior moments, the serial-correlation
%   diagnostics and, with two shock sides, the contractionary vs
%   expansionary comparison. It draws nothing and writes no files (see
%   blp_plot.m and blp_report.m), so it can also be compiled with MATLAB
%   Coder (the BLP web tool does this).
%
%   If you use this BLP method and code, please cite "Diminishing Monetary
%   Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by
%   Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming).
%
%   Inputs
%     endogenous_variables  T x N response variables; with proxy_first = 1
%                           the first is the variable the shock proxies for
%     shock                 T x k shock/instrument series (raw: positive and
%                           negative parts are split here when
%                           opts.sign_asymmetry is true)
%     opts                  struct of settings. Every field is optional;
%                           an omitted field takes the default below (the
%                           values of BLP_Gibbs_linear_NZ_run.m).
%
%   Settings (opts fields) and defaults -- see BLP_Gibbs_linear_NZ_run.m for
%   what each one does
%     Data:      controls 0, block_exogenous_controls 0, dummies1 / dummies2
%                zeros(T,1), sign_asymmetry false, monthly 0, proxy_first 1
%     Global:    iv 0, p 4, h_max 20 (60 if monthly), normalize 0, c_level 0.68
%                (0.99 if prior_only), ld 0, ps 0, trend 1, prior_only 0
%     Serial correlation: neweywest 1, ac 1, scc_origin 'same',
%                control_truncation 1, leads 1
%     Priors:    minnesota_lr 0, lambda_irf 30, smoothing 1, lambda_smooth 8,
%                gamma_lr 0.99 / peak 6 / base 12 (monthly: 0.999 / 18 / 20),
%                minnesota_lags 0, lambda_lags 1, minnesota_variance 1,
%                lambda_var 50, horizon_expand 0, minnesota_controls 1,
%                lambda_controls 1/3, mean_decay 0.75, prior_iv 1,
%                iv_prior_mean 1, iv_prior_var 0.25, impact_prior 1,
%                lambda_impact 0.5, lambda_impact_others 15, sign_lag -1,
%                sign_restrictions [] (legacy restrictions in GEN_BETA.m)
%     Sampler:   N0 500 burn-in, MM 1500 retained draws, seed (if given,
%                rng(seed) first), verbose true, show_progress true,
%                print_every 500
%
%   Output (struct est)
%     irfs, ses, irfs_lower, irfs_upper    classical LP, (h_max+1) x (l*N)
%     Bayes_irfs, Bayes_ses, Bayes_irfs_median, Bayes_irfs_lower,
%     Bayes_irfs_upper                     BLP, (h_max+1) x (l*N)
%     posterior_moments                    moments_fcn of the IRF draws (and
%                                          of the change-in-IRF draws with
%                                          smoothing), as in results.txt
%     avg_corrhmm, avg_corrmm, avg_corr2mm summary serial correlations
%     sc_pe, sc_sd, sc_lower, sc_upper     1st-order serial correlation of
%     sc2_pe, sc2_lower, sc2_upper         residuals (95%), 2nd order and
%     sc5_pe, sc5_sd, sc5_lower, sc5_upper 5th order, (h_max+1) x N
%     Bayes_irfs_compare, Bayes_ses_compare, Bayes_irfs_lower_compare,
%     Bayes_irfs_upper_compare             with l > 1: first side minus the
%                                          others, (h_max+1) x ((l-1)*N);
%                                          empty otherwise
%     irfmm, irfdiffmm                     the IRF draws after normalization
%     N, k, l, h_max, c_level, norm_sign, iv, prior_only, smoothing
%                                          settings the plots/report need

shock_series = shock; %the shock/instrument series used below (split by sign under sign_asymmetry)
coder.varsize('shock_series', [Inf 2], [1 1]);
coder.varsize('norm_sign', [2 1], [1 0]);
coder.varsize('irfdiffmm', 'Bayes_irfs_compare', 'Bayes_ses_compare', 'Bayes_irfs_lower_compare', ...
    'Bayes_irfs_upper_compare', 'irfmm_compare', [Inf Inf]); %MATLAB Coder (no effect in MATLAB)

if nargin < 3
    opts = struct();
end

seed = getopt(opts, 'seed', []);
if ~isempty(seed)
    rng(seed); %fix seed for replicability
end

%% DATA
controls                 = getopt(opts, 'controls', 0);
block_exogenous_controls = getopt(opts, 'block_exogenous_controls', 0);
dummies1 = getopt(opts, 'dummies1', zeros(size(endogenous_variables,1),1));
dummies2 = getopt(opts, 'dummies2', zeros(size(endogenous_variables,1),1));

norm_sign = ones(size(shock_series,2),1); %1 normalizes as a contractionary monetary policy shock

shock_series_positive = shock_series.*(shock_series>0);
shock_series_negative = shock_series.*(shock_series<0);

sign_asymmetry = getopt(opts, 'sign_asymmetry', false);
if sign_asymmetry
    norm_sign = [1;-1]; %multiplies second shock by -1 to normalize as an expansionary shock
    shock_series = [norm_sign(1)*shock_series_positive,norm_sign(2)*shock_series_negative];
end

monthly = getopt(opts, 'monthly', 0);
proxy_first = getopt(opts, 'proxy_first', 1);

T = length(endogenous_variables); %#ok<NASGU>
N = size(endogenous_variables,2); %number of endogenous variables
k = size(shock_series,2); %number of shocks series

iv = getopt(opts, 'iv', 0);
if iv && ~proxy_first
    error('iv=1 requires proxy_first=1 (LP-IV instruments the first response variable with the shock series).');
end
if iv
    if sign_asymmetry
        l = 2;
    else
        l = 1;
    end
else
    l = k; %number of shocks/instrumented variables (one shock per instrumented variable in the non-IV case)
end

%% GLOBAL SETTINGS
p = getopt(opts, 'p', 4);
if monthly
    h_max = getopt(opts, 'h_max', 60);
else
    h_max = getopt(opts, 'h_max', 20);
end
normalize = getopt(opts, 'normalize', 0);
if normalize && ~proxy_first
    error('normalize=1 requires proxy_first=1 (IRFs are normalized by the impact on the first, proxied response variable).');
end
ld = getopt(opts, 'ld', 0);
ps = getopt(opts, 'ps', 0);
trend = getopt(opts, 'trend', 1);
if ps == 1 && (ld ~= 1 || iv ~= 0)
    error('ps=1 (Piger-Stockwell specification) requires ld=1 and iv=0: with ld=0 the response variable''s own lag is dropped from the regression entirely under ps=1, and with iv~=0 the ps setting has no effect at all (the control-function branch is ps-invariant). Set ld=1 and iv=0, or use ps=0.');
end

prior_only = getopt(opts, 'prior_only', 0);
if prior_only
    c_level = getopt(opts, 'c_level', 0.99);
else
    c_level = getopt(opts, 'c_level', 0.68);
end

%% AUTOCORRELATION CORRECTION
neweywest = getopt(opts, 'neweywest', 1);
ac = getopt(opts, 'ac', 1);
scc_origin = getopt(opts, 'scc_origin', 'same');
control_truncation = getopt(opts, 'control_truncation', 1);
leads = getopt(opts, 'leads', 1);
if leads==-1
    [~,shock_series_resids]=ARp_fcn(shock_series,p,0,0,0);
    shock_series=shock_series_resids;
end

%% INFORMATIVE PRIORS FOR BLP ANALYSIS
minnesota_lr = getopt(opts, 'minnesota_lr', 0);
lambda_irf = getopt(opts, 'lambda_irf', 30);
smoothing = getopt(opts, 'smoothing', 1);
lambda_smooth = getopt(opts, 'lambda_smooth', 8);
if monthly
    gamma_lr = getopt(opts, 'gamma_lr', 0.999);
    peak = getopt(opts, 'peak', 18);
    base = getopt(opts, 'base', 20);
else
    gamma_lr = getopt(opts, 'gamma_lr', 0.99);
    peak = getopt(opts, 'peak', 6);
    base = getopt(opts, 'base', 12);
end
minnesota_lags = getopt(opts, 'minnesota_lags', 0);
lambda_lags = getopt(opts, 'lambda_lags', 1);
minnesota_variance = getopt(opts, 'minnesota_variance', 1);
lambda_var = getopt(opts, 'lambda_var', 50);
horizon_expand = getopt(opts, 'horizon_expand', 0);
minnesota_controls = getopt(opts, 'minnesota_controls', 1);
lambda_controls = getopt(opts, 'lambda_controls', 1/3);
mean_decay = getopt(opts, 'mean_decay', 0.75);
prior_iv = getopt(opts, 'prior_iv', 1);
iv_prior_mean = getopt(opts, 'iv_prior_mean', 1);
iv_prior_var = getopt(opts, 'iv_prior_var', 0.5^2);
impact_prior = getopt(opts, 'impact_prior', 1);
lambda_impact = getopt(opts, 'lambda_impact', 0.5);
lambda_impact_others = getopt(opts, 'lambda_impact_others', 15);
sign_lag = getopt(opts, 'sign_lag', -1);
sign_restrictions = getopt(opts, 'sign_restrictions', []);

%% Internal/derived settings
n_x = 0;
orthogonalize = 1;
p_max = p;

%% Classical LP using OLS or IV
[irfs, ses, ~, ~] = CLP_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,l,orthogonalize,dummies1,dummies2,norm_sign,iv,h_max,p_max,neweywest,ld,leads,ps,trend);

if normalize == 1  %rescale irfs to be for unit shock in terms of impact on OCR
normalize_factor = zeros(l,1);
for i=1:l
    normalize_factor(i) = irfs(1,i);
end
for j=1:N
    for i=1:l
            irfs(:,(j-1)*l+i)=norm_sign(i)*irfs(:,(j-1)*l+i)./normalize_factor(i);
            ses(:,(j-1)*l+i)=ses(:,(j-1)*l+i)./abs(normalize_factor(i));
            ses(1,i)=0;
    end
end
end

%Construct confidence bands
irfs_lower=irfs-norminv(1-(1-c_level)/2)*ses;
irfs_upper=irfs+norminv(1-(1-c_level)/2)*ses;

%% Bayesian LP using Gibbs -- via BLP_gibbs_linear_core.m
N0 = getopt(opts, 'N0', 500);
MM = getopt(opts, 'MM', 1500);

copts = struct();
copts.norm_sign = norm_sign;
copts.n_x       = n_x;
copts.l         = l;
copts.controls                 = controls;
copts.block_exogenous_controls = block_exogenous_controls;
copts.dummies1                 = dummies1;
copts.dummies2                 = dummies2;
copts.p     = p;
copts.h_max = h_max;
copts.iv    = iv;
copts.orthogonalize = orthogonalize;
copts.c_level = c_level;
copts.ld    = ld;
copts.ps    = ps;
copts.trend = trend;
copts.neweywest = neweywest;
copts.ac        = ac;
copts.scc_origin    = scc_origin;
copts.control_truncation = control_truncation;
copts.leads     = leads;
copts.minnesota_lr = minnesota_lr;
copts.lambda_irf   = lambda_irf;
copts.smoothing     = smoothing;
copts.lambda_smooth = lambda_smooth;
copts.gamma_lr      = gamma_lr;
copts.peak          = peak;
copts.base          = base;
copts.minnesota_lags = minnesota_lags;
copts.lambda_lags    = lambda_lags;
copts.minnesota_variance = minnesota_variance;
copts.lambda_var         = lambda_var;
copts.horizon_expand     = horizon_expand;
copts.minnesota_controls = minnesota_controls;
copts.lambda_controls    = lambda_controls;
copts.mean_decay         = mean_decay;
copts.prior_iv      = prior_iv;
copts.iv_prior_mean = iv_prior_mean;
copts.iv_prior_var  = iv_prior_var;
copts.proxy_first          = proxy_first;
copts.impact_prior         = impact_prior;
copts.lambda_impact        = lambda_impact;
copts.lambda_impact_others = lambda_impact_others;
copts.sign_lag = sign_lag;
copts.sign_restrictions = sign_restrictions;
copts.prior_only = prior_only;
copts.N0 = N0;
copts.MM = MM;
copts.verbose = getopt(opts, 'verbose', true);
copts.show_progress = getopt(opts, 'show_progress', true);
copts.print_every = getopt(opts, 'print_every', 500);
if isfield(opts, 'scc_control')
    copts.scc_control = opts.scc_control;
end

result = BLP_gibbs_linear_core(endogenous_variables, shock_series, copts);

irfmm     = result.irfmm;
irfdiffmm = result.irfdiffmm;
corrmm    = result.corrmm;
corr2mm   = result.corr2mm;
corr5mm   = result.corr5mm;
corrhmm   = result.corrhmm;

if normalize == 1  %rescale irfs to be for unit shock in terms of impact on OCR
normalize_factor_b = zeros(1,l);
for i=1:l
    normalize_factor_b(i) = mean(irfmm(:,i)); %normalize with posterior mean to get identical results to OLS given diffuse/improper priors
end
for h=0:h_max
    for j=1:N
        for i=1:l
            irfmm(:,h*N*l+(j-1)*l+i)=norm_sign(i)*irfmm(:,h*N*l+(j-1)*l+i)./normalize_factor_b(i);
            if smoothing == 1
            irfdiffmm(:,h*N*l+(j-1)*l+i)=norm_sign(i)*irfdiffmm(:,h*N*l+(j-1)*l+i)./normalize_factor_b(i);
            end
        end
    end
end
    for i=1:l
    irfmm(:,i)=norm_sign(i).*ones(size(irfmm,1),1);
    if smoothing == 1
    irfdiffmm(:,i)=norm_sign(i).*ones(size(irfmm,1),1);
    end
    end
end

if smoothing == 1
    posterior_moments=moments_fcn([irfmm,irfdiffmm],c_level);
else
    posterior_moments=moments_fcn(irfmm,c_level);
end

%Store BLP results in same format as CLP
[Bayes_irfs, Bayes_ses, Bayes_irfs_median, Bayes_irfs_lower, Bayes_irfs_upper] = by_horizon(posterior_moments, l*N, h_max);

avg_corrhmm = mean(mean(corrhmm)); %average absolute value of sample correlations of errors across variables for each horizon
avg_corrmm  = mean(mean(corrmm)); %average first-order serial correlation across all variables and horizon
avg_corr2mm = mean(mean(corr2mm(:,2*N+1:end))); %second-order serial correlation averaged over all variables and horizons h>=2

%Serial correlation of residuals (95% bands)
[sc_pe, sc_sd, ~, sc_lower, sc_upper] = by_horizon(moments_fcn(corrmm,0.95), N, h_max);
[sc2_pe, ~, ~, sc2_lower, sc2_upper] = by_horizon(moments_fcn(corr2mm,0.95), N, h_max);
[sc5_pe, sc5_sd, ~, sc5_lower, sc5_upper] = by_horizon(moments_fcn(corr5mm,0.95), N, h_max);

%% For multiple shocks, calculate difference in IRFs for same unit shock
%normalized to be positive and comparison to first shock
Bayes_irfs_compare = zeros(h_max+1,0);
Bayes_ses_compare = zeros(h_max+1,0);
Bayes_irfs_lower_compare = zeros(h_max+1,0);
Bayes_irfs_upper_compare = zeros(h_max+1,0);
if l>1
irfmm_compare = zeros(size(irfmm,1),(l-1)*N*(h_max+1));
col = 0;
for h=0:h_max
    for j=1:N
        for i=2:l
            col = col + 1;
            irfmm_compare(:,col) = norm_sign(1)*irfmm(:,h*N*l+(j-1)*l+1)-norm_sign(i)*irfmm(:,h*N*l+(j-1)*l+i);
        end
    end
end
posterior_moments_compare=moments_fcn(irfmm_compare,c_level);
[Bayes_irfs_compare, Bayes_ses_compare, ~, Bayes_irfs_lower_compare, Bayes_irfs_upper_compare] = ...
    by_horizon(posterior_moments_compare, (l-1)*N, h_max);
end

est = struct('irfs', irfs, 'ses', ses, 'irfs_lower', irfs_lower, 'irfs_upper', irfs_upper, ...
    'Bayes_irfs', Bayes_irfs, 'Bayes_ses', Bayes_ses, 'Bayes_irfs_median', Bayes_irfs_median, ...
    'Bayes_irfs_lower', Bayes_irfs_lower, 'Bayes_irfs_upper', Bayes_irfs_upper, ...
    'posterior_moments', posterior_moments, ...
    'avg_corrhmm', avg_corrhmm, 'avg_corrmm', avg_corrmm, 'avg_corr2mm', avg_corr2mm, ...
    'sc_pe', sc_pe, 'sc_sd', sc_sd, 'sc_lower', sc_lower, 'sc_upper', sc_upper, ...
    'sc2_pe', sc2_pe, 'sc2_lower', sc2_lower, 'sc2_upper', sc2_upper, ...
    'sc5_pe', sc5_pe, 'sc5_sd', sc5_sd, 'sc5_lower', sc5_lower, 'sc5_upper', sc5_upper, ...
    'Bayes_irfs_compare', Bayes_irfs_compare, 'Bayes_ses_compare', Bayes_ses_compare, ...
    'Bayes_irfs_lower_compare', Bayes_irfs_lower_compare, 'Bayes_irfs_upper_compare', Bayes_irfs_upper_compare, ...
    'irfmm', irfmm, 'irfdiffmm', irfdiffmm, ...
    'N', N, 'k', k, 'l', l, 'h_max', h_max, 'c_level', c_level, 'norm_sign', norm_sign, ...
    'iv', iv, 'prior_only', prior_only, 'smoothing', smoothing);
end

function [pe, sd, med, lower, upper] = by_horizon(moments, w, h_max)
%BY_HORIZON  Rearrange moments_fcn rows (w per horizon) into (h_max+1) x w
%   matrices of mean, std dev, median, lower and upper percentile, as the
%   run script's "Store ... in same format as CLP" loops did.
pe = zeros(h_max+1,w); sd = zeros(h_max+1,w); med = zeros(h_max+1,w);
lower = zeros(h_max+1,w); upper = zeros(h_max+1,w);
for h=0:h_max
    rows = w*h+1:w*h+w;
    pe(h+1,:)    = moments(rows,1)';
    sd(h+1,:)    = moments(rows,2)';
    med(h+1,:)   = moments(rows,3)';
    lower(h+1,:) = moments(rows,4)';
    upper(h+1,:) = moments(rows,5)';
end
end
