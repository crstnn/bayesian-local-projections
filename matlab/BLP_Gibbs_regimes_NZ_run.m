%BLP_Gibbs_regimes_NZ_run.m
%
%Run code to estimate smooth-transition regime-switching Bayesian Local
%Projections (BLP) using Gibbs sampling with New Zealand data. When the
%threshold is estimated, it is drawn by a partially collapsed Gibbs step: a
%Griddy Gibbs draw (Ritter and Tanner, 1992) with each regression's
%coefficients integrated out (van Dyk and Park, 2008), using the impact
%(h=0) regressions only -- see BLP_gibbs_regimes_core.m
%
%If you use this BLP method and code, please cite "Diminishing Monetary
%Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by
%Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming)
%
%Allows Autocorrelation Correction (AC) using controls, SUR inferences across horizons
%Allows for Covid dummies in 2020Q2 and 2020Q3 to handle outliers in real GDP
%Allows for ZLB dummies from 2020Q2 to 2021Q3 to handle ZLB on OCR
%Allows block exogenous controls such as US variables for an SOE
%Allows contractionary and expansionary shocks to have different effects
%(sign_asymmetry)
%
%Bayesian posterior bands are equal-tailed
%
%Set to run 1000 burn-in and 3000 additional draws, as in the paper.
%
%The estimation is in blp_regimes_estimate.m (any data and settings), the
%figures in blp_regimes_plot.m and the summary in blp_regimes_report.m. This
%script sets up the NZ application and calls them. Every setting below is a
%field of opts; any left out takes its default, and all settings and
%defaults are listed in blp_defaults.m (model 'regimes', whose defaults are
%the paper's nonlinear baseline). A misspelled option name stops with an
%error. results.txt ends with the settings that matter for the run.
%
% Code last updated by James Morley on 23 December 2026 

clear all
close all
clc

addpath([pwd '/_func/'])

opts = struct();
opts.seed = 9999; %fix seed for replicability


%% IMPORT and SETUP DATA
data = xlsread('data_NZ.xlsx','Main');
time = data(:,1);
t1 = find(time==2000.25);
t2 = find(time==2025.75);

data = data(t1:t2,:);
dates = data(:,1); %for the figures over time

endogenous_variables = [data(:,2),data(:,4:6)]; %OCR LnGDP Inflation LnTWI(real)
var_names = {'Cash rate','GDP','Inflation','TWI'}; %panel titles in the figures, in the column order of endogenous_variables
var_units = {'ppts','log points','ppts','log points'}; %y-axis labels in the figures
%opts.controls = data(:,x); %Controls to also include on the RHS
opts.controls = 0; %uncomment to not include extra controls

opts.block_exogenous_controls = data(:,10:12); %Block exogenous controls (LWIP, LOIL, LCOMD) that have contemporaneous values included along with the lags
%opts.block_exogenous_controls = 0; %uncomment to not include extra block exogenous controls

shock_series = data(:,8); %Augmented RR shock -- our baseline Romer-Romer type monetary policy shock series

%Outlier dummies: one per date (dummies_from_dates_fcn.m), with
%dummy_equations saying which response variables' equations each enters
%(one row per variable, in the column order of endogenous_variables; one
%column per dummy; [] = every equation). Each dummy is dated at the outcome
%date t+h in every horizon's regression, so it suits brief outliers
opts.dummies = dummies_from_dates_fcn(data(:,1), [2020.25 2020.5]); %Covid: 2020Q2 and 2020Q3
opts.dummy_equations = [0 0; 1 1; 0 0; 0 0]; %GDP equation only
%ZLB dummies for 2020Q2-2021Q3 in the OCR equation too (robustness check):
%opts.dummies = dummies_from_dates_fcn(data(:,1), [2020.25 2020.5, 2020.25:0.25:2021.5]);
%opts.dummy_equations = [zeros(1,2), ones(1,6); ones(1,2), zeros(1,6); zeros(2,8)];
%opts.dummies = []; %uncomment to remove all dummies
%(opts.dummies1 and opts.dummies2, for the first and the second variable's equation only, still work)

transition_variable = data(:,15); %transition variable for the regimes, in its original units (standardized inside blp_regimes_estimate.m). 15 = BN_cyclical_debt_laggedGDP (IMF gross government debt, the paper's baseline); 16 = business_cycle_conditions_MA7_unadjusted (business cycle regimes, with opts.threshold_level_pct = 20 instead of threshold_level, and opts.estimate_threshold = false)

opts.sign_asymmetry = false; %set to true to allow contractionary and expansionary shocks to have different effects; the shock is then split into its positive (contractionary) and negative (expansionary, normalized by -1) parts inside blp_regimes_estimate.m


%% THRESHOLD: ESTIMATE IT, OR FIX IT?
opts.estimate_threshold = true; %true estimates the threshold (paper's baseline); false imposes it at threshold_level (or threshold_level_pct) below
opts.threshold_level = 0; %imposed/calibrated threshold as a value of the transition variable, in its original units: 0 for a gap such as cyclical debt. Used for the classical LP comparison and as the starting value when estimated (default: the median, or the prior's centre when estimated). An imposed threshold must be between the 10th and 90th percentiles
%opts.threshold_level_pct = 20; %instead, as a percentile of the transition variable, in percent (e.g., 20 for business cycle regimes, 50 for the median; between 10 and 90). Set only one of threshold_level and threshold_level_pct
opts.logistic_gamma = 3; %transition smoothing parameter gamma, fixed (2.5 and 3.5 in the paper's robustness checks)

%Prior on the threshold (when estimated). Two options:
% 'informative' (paper's baseline): Beta prior on the threshold's percentile
%   in the transition variable, with concentration a0_beta+b0_beta = 200,
%   over the full range of the transition variable
% 'flat': flat prior on the threshold's percentile between trimming bounds
%   (default 10% of observations trimmed at each end). If the posterior
%   piles up at an end of the range, results.txt, the Command Window and the
%   threshold figure say so, suggesting the informative prior with a prior
%   mean instead (opts.threshold_flat_fallback = true re-estimates with the
%   informative prior automatically)
%The figures include the threshold's posterior against its prior.
opts.threshold_prior = 'informative';
opts.a0_beta = 100;
opts.b0_beta = 100;
opts.threshold_prior_center_value = 0; %centre the Beta prior at the percentile of this value of the transition variable, in its original units: 0, about the 32nd percentile of cyclical debt, as in the paper (the default, if no centre is set, is the median). The centre must be between the 10th and 90th percentiles
%opts.threshold_prior_center_pct = 50; %instead, centre it at this percentile, in percent (between 10 and 90; e.g., 50 for the median, 20). Set only one of the two
%opts.threshold_prior = 'flat'; opts.threshold_trim = 10; %flat prior, trimming this percent of observations at each end (between 0 and 50)
%opts.threshold_prior_space = 'level'; %reproduces the results before December 2026: Beta density at the threshold's empirical percentile used as a density over its value (default 'percentile': the prior is literally on the percentile)

%Threshold sampler: partially collapsed Griddy Gibbs (each regression's
%coefficients integrated out) on a grid evenly spaced in percentiles of the
%transition variable, using the impact (h=0) regressions only
opts.threshold_sampler = 'collapsed';
opts.collapsed_ngrid = 150; %number of grid points
opts.threshold_loglik_horizons = 0; %0 = impact (h=0, one-step) regressions only, which avoids double counting across horizons (paper's baseline); 0:h_max uses every horizon
opts.threshold_loglik_weight = 1; %1 = no down-weighting

%Regime-difference prior: prior SD (standardized units) of the difference
%between the two regimes' coefficients on each non-shock regressor except
%the intercept; Inf = off
opts.lambda_regime_diff = 4;


%% GLOBAL SETTINGS
opts.p = 4; %number of lags to include in controls
opts.monthly = 0; %data frequency: 0 = quarterly (as in the NZ application), 1 = monthly. Switches the shape-prior hyperparameters (peak, base, gamma_lr) and the prior on extra lagged previous-horizon disturbances (mean_decay, scc_offset) to their recommended monthly values and the default h_max to 60 months (5 years)
%opts.h_max = 20;   %maximum horizon for IRFs (default 5 years: 20 quarters, or 60 months when monthly=1)
opts.proxy_first = 1; %1 (default) if the shock series is a proxy for the FIRST response variable in endogenous_variables (here the OCR) -- put the proxied variable first. Set to 0 if the shock series does not proxy for any response variable: normalize must then be 0, and the impact prior treats variable 1 like the other response variables
opts.normalize = 1; %set to 1 to rescale IRFs by initial impact on first outcome variable (e.g., OCR). Requires proxy_first=1
%opts.c_level = 0.68; %coverage for bands (default 0.68, or 0.99 when prior_only=1)
opts.ld = 1; %set to 1 to consider long differences specification
opts.ps = 1; %set to 1 to use Piger-Stockwell controls of first differences of response variable -- requires ld=1
opts.trend = 1; %1 includes a linear time trend with the intercept in every LP regression (as in the paper); 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences). Applies to the BLP and to the classical LP comparisons

opts.prior_only = 0; %set to 1 to simulate every draw from the prior instead of the data-conditioned posterior (an estimated threshold is then also drawn from its prior alone; e.g., to see what the informative priors imply for the IRFs). Requires minnesota_variance=1 below


%% AUTOCORRELATION CORRECTION
opts.neweywest = 1; %set to 1 to use Newey-West standard errors for Classical LP, OLS otherwise
opts.ac = 1; %1 = control for serial correlation with the previous-horizon disturbance of the same variable (as in the paper); 0 = no control
    opts.scc_lags = 1; %number of lagged previous-horizon disturbances as controls (1 as in the paper). Old name: control_truncation. Horizon h uses min(h,scc_lags) of them; keeping scc_lags at or below about h_max/2 leaves horizons h > scc_lags at which the remaining order-(scc_lags+1) serial correlation can be checked
opts.leads = 1; %set to 1 to control for leads and lags of MP shock or -1 to consider AR(p) correction


%% INFORMATIVE PRIORS FOR BLP ANALYSIS
%opts.uninformative = 1; %uncomment for the paper's uninformative prior (as in the Monte Carlo): sets smoothing=0, impact_prior=0, sign_lag=-1 (remove those settings below, or it stops with an error), so only the priors on the residual variance and the serial correlation control (and the regime-difference and threshold priors) stay proper. Not allowed with prior_only=1
opts.smoothing = 1; %set to 1 to estimate using changes in IRFs to impose smoothing shape prior
    opts.lambda_smooth = 8; %set low to smooth IRFs -- kept the same across frequencies
    %Shape prior defaults: quarterly gamma_lr = 0.99, peak = 6, base = 12;
    %monthly (monthly=1) 0.999, 18, 20 -- see BLP_Gibbs_linear_NZ_run.m.
    %Uncomment to set them yourself:
    %opts.gamma_lr = 0.99;
    %opts.peak = 6;
    %opts.base = 12;

opts.minnesota_variance = 1; %set to 1 to put Minnesota like prior on variance of residual
    opts.lambda_var = 50; %9 (50) implies prior standard deviation of about 1 (0.23) if target mode is 1

opts.minnesota_controls = 1; %set to 1 to put a prior on the coefficients on the lagged previous-horizon disturbances if ac=1
    opts.lambda_controls = (1/3); %prior standard deviation on lag 1 (the only lag when scc_lags=1, with prior mean 1). With scc_lags>1, lag j has prior mean mean_decay^(j-1) and standard deviation lambda_controls*(1+scc_offset)/(j+scc_offset) -- see _func/scc_prior_fcn.m

opts.impact_prior = 1; %set to 1 to impose prior of norm_sign on initial effects of shock on policy variable
    opts.lambda_impact = 0.5; %set shrinkage on impact prior for OCR
    opts.lambda_impact_others = 15; %set shrinkage on impact priors for other variables, noting larger is less informative, but implies larger prior mean for IRFs when considering sign restrictions

opts.sign_lag = 0; %restrictions below bind for horizons h=0,...,sign_lag (0 = impact only); set to -1 for no sign restrictions
opts.sign_restrictions = [1;-1;-1;1]; %one entry per endogenous variable, in the column order of endogenous_variables: +1 = response non-negative, -1 = non-positive, 0 = unrestricted, applied in both regimes. Stated for a contractionary shock and flipped automatically for the expansionary side under sign_asymmetry. NZ: OCR rises, GDP and inflation fall, real TWI appreciates


%% ADVANCED / LEGACY OPTIONS (not needed for the paper's specifications; defaults shown)
%opts.threshold_sampler = 'collapsed'; %'griddy' (coefficients held at their draws, finer grid: opts.griddy_ngrid = 2000) or 'mh' (random-walk Metropolis-Hastings: opts.proposal_scale = 0.00025, opts.t_nu = 3) are the earlier alternatives
%opts.grid_spacing = ''; %'' = 'percentile' for 'collapsed', 'level' for 'griddy'
%opts.threshold_lower = []; opts.threshold_upper = []; %limits of the threshold's range, in original units; [] = set by threshold_trim (the min and max of the transition variable with no trimming, the default for the informative prior)
%opts.regime_diff_intercept = false; %true also puts the regime-difference prior on the intercept
%opts.scc_origin = 'same'; %'next' reproduces the code before Nov 2026, which with long differences used the previous-horizon disturbance from origin t+1
%opts.minnesota_lr = 0; opts.lambda_irf = 30; opts.minnesota_lags = 0; opts.lambda_lags = 1; opts.horizon_expand = 0;


%% Bayesian LP using Gibbs
opts.N0 = 1000;       %NUMBER OF DRAWS TO LEAVE OUT (burn-in)
opts.MM = 3000;       %NUMBER OF DRAWS AFTER BURN-IN
opts.print_every = 500;


%% ESTIMATE, REPORT AND PLOT
est = blp_regimes_estimate(endogenous_variables, shock_series, transition_variable, opts); %classical LP and BLP by regime
blp_regimes_report(est); %summary in results.txt and the Command Window
blp_regimes_plot(est, var_names, var_units, dates); %figures
