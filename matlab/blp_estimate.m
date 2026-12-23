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
%                           an omitted field takes its default. All
%                           settings and defaults are listed in
%                           blp_defaults.m; see BLP_Gibbs_linear_NZ_run.m
%                           for what each one does. A misspelled option
%                           name stops with an error.
%
%   Output (struct est)
%     irfs, ses, irfs_lower, irfs_upper    classical LP, (h_max+1) x (l*N)
%     Bayes_irfs, Bayes_ses, Bayes_irfs_median, Bayes_irfs_lower,
%     Bayes_irfs_upper                     BLP, (h_max+1) x (l*N)
%     posterior_moments                    moments_fcn of the IRF draws (and
%                                          of the change-in-IRF draws with
%                                          smoothing), as in results.txt
%     avg_corrhmm, avg_corrmm, avg_corr2mm summary serial correlations
%     sc_pe, sc_sd, sc_lower, sc_upper     serial correlation of residuals
%     sc2_pe, sc2_lower, sc2_upper         (95%) of orders sc_orders(1),
%     sc5_pe, sc5_sd, sc5_lower, sc5_upper sc_orders(2) and sc_orders(3),
%                                          (h_max+1) x N; NaN where undefined
%     sc_orders                            [1, L+1, L+4] for L lagged
%                                          previous-horizon disturbances
%                                          ([1 2 5] in the baseline; the
%                                          field names keep the baseline
%                                          orders)
%     Bayes_irfs_compare, Bayes_ses_compare, Bayes_irfs_lower_compare,
%     Bayes_irfs_upper_compare             with l > 1: first side minus the
%                                          others, (h_max+1) x ((l-1)*N);
%                                          empty otherwise
%     irfmm, irfdiffmm                     the IRF draws after normalization
%     N, k, l, h_max, c_level, norm_sign, iv, prior_only, smoothing
%                                          settings the plots/report need
%     opts                                 every setting used, including
%                                          defaults (from blp_defaults.m)

shock_series = shock; %the shock/instrument series used below (split by sign under sign_asymmetry)
coder.varsize('shock_series', [Inf 2], [1 1]);
coder.varsize('norm_sign', [2 1], [1 0]);
coder.varsize('irfdiffmm', 'Bayes_irfs_compare', 'Bayes_ses_compare', 'Bayes_irfs_lower_compare', ...
    'Bayes_irfs_upper_compare', 'irfmm_compare', [Inf Inf]); %MATLAB Coder (no effect in MATLAB)

if nargin < 3
    opts = struct();
end

o = blp_defaults(opts, size(endogenous_variables,1)); %every setting, with the defaults for any not given (see blp_defaults.m)

seed = o.seed;
if ~isempty(seed)
    rng(seed); %fix seed for replicability
end

%% DATA
controls                 = o.controls;
block_exogenous_controls = o.block_exogenous_controls;

norm_sign = ones(size(shock_series,2),1); %1 normalizes as a contractionary monetary policy shock

shock_series_positive = shock_series.*(shock_series>0);
shock_series_negative = shock_series.*(shock_series<0);

sign_asymmetry = o.sign_asymmetry;
if sign_asymmetry
    norm_sign = [1;-1]; %multiplies second shock by -1 to normalize as an expansionary shock
    shock_series = [norm_sign(1)*shock_series_positive,norm_sign(2)*shock_series_negative];
end

proxy_first = o.proxy_first;

T = length(endogenous_variables); %#ok<NASGU>
N = size(endogenous_variables,2); %number of endogenous variables
[dummies_all, dummy_eq] = dummy_setup_fcn(o.dummies, o.dummy_equations, o.dummies1, o.dummies2, T, N); %dummies and the equations they enter (see dummy_setup_fcn.m)
k = size(shock_series,2); %number of shocks series

iv = o.iv;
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
p = o.p;
h_max = o.h_max; %default 20 quarters, or 60 months when monthly=1
%Each dummy must be nonzero in the sample of every horizon's regression
%(observations p+1+h to T); otherwise its column is all zeros there
if ~isempty(dummies_all) && T >= p+1+h_max && ~all(any(dummies_all(p+1+h_max:T,:) ~= 0, 1))
    error('Each dummy (outlier date) must fall in the sample used at every horizon: at least p+h_max+1 = %d observations after the start of the sample.', p+h_max+1);
end
normalize = o.normalize;
if normalize && ~proxy_first
    error('normalize=1 requires proxy_first=1 (IRFs are normalized by the impact on the first, proxied response variable).');
end
ld = o.ld;
ps = o.ps;
trend = o.trend;
if ps == 1 && (ld ~= 1 || iv ~= 0)
    error('ps=1 (Piger-Stockwell specification) requires ld=1 and iv=0: with ld=0 the response variable''s own lag is dropped from the regression entirely under ps=1, and with iv~=0 the ps setting has no effect at all (the control-function branch is ps-invariant). Set ld=1 and iv=0, or use ps=0.');
end

prior_only = o.prior_only;
if prior_only && o.smoothing == 0 && o.minnesota_lr == 0
    error('BLP:priorOnlyFlat', 'prior_only=1 needs a proper prior on the impulse responses: with smoothing=0 (e.g., uninformative=1) and minnesota_lr=0, the responses beyond impact have an essentially flat prior (variance 1e10 times the residual variance), so simulated prior bands are meaningless. Use the shape prior (smoothing=1) to simulate from the prior.');
end
c_level = o.c_level; %default 0.68, or 0.99 when prior_only=1

%% AUTOCORRELATION CORRECTION
neweywest = o.neweywest;
leads = o.leads;
if leads==-1
    [~,shock_series_resids]=ARp_fcn(shock_series,p,zeros(T,0),false(size(shock_series,2),0),0); %no dummies (empty arrays rather than 0, 0 so MATLAB Coder sees consistent types)
    shock_series=shock_series_resids;
end

%% PRIORS (only the smoothing switch is needed here; the core reads the rest)
smoothing = o.smoothing;

%% Internal/derived settings
n_x = 0;
orthogonalize = 1;
p_max = p;

%% Classical LP using OLS or IV
[irfs, ses, ~, ~] = CLP_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,l,orthogonalize,dummies_all,dummy_eq,norm_sign,iv,h_max,p_max,neweywest,ld,leads,ps,trend);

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
%Every setting goes to the core, plus the internal ones derived above
copts = blp_defaults(opts, size(endogenous_variables,1), ...
    struct('norm_sign', norm_sign, 'l', l, 'n_x', n_x, 'orthogonalize', orthogonalize));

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

sc_orders = result.sc_orders;
L_sc = sc_orders(2) - 1; %number of lagged previous-horizon disturbances used
avg_corrhmm = mean_omitnan(corrhmm); %average absolute value of sample correlations of errors across variables for each horizon
avg_corrmm  = mean_omitnan(corrmm); %average first-order serial correlation across all variables and horizon
avg_corr2mm = mean_omitnan(corr2mm(:,(L_sc+1)*N+1:end)); %order-(L+1) serial correlation averaged over all variables and horizons h>=L+1 (second order, h>=2, in the baseline)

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
    'iv', iv, 'prior_only', prior_only, 'smoothing', smoothing, 'sc_orders', sc_orders, 'opts', o);
end

function m = mean_omitnan(X)
%MEAN_OMITNAN  mean(mean(X)) as before when X has no NaN; otherwise the mean
%   of the non-NaN entries (e.g., LP-IV, where the h = 0 entry for the
%   instrumented variable is NaN). NaN if every entry is NaN or X is empty.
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
