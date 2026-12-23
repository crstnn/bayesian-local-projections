%BLP_Gibbs_linear_run.m
%
%Run code to estimate Bayesian Local Projections (BLP) using Gibbs sampling
%with monthly data: an example of the monthly settings, with the response of
%U.S. industrial production to trade policy uncertainty (TPU) shocks
%(changes in log TPU), 1960M2-2026M10, as in indpro_tpu.xlsx
%
%If you use this BLP method and code, please cite "Diminishing Monetary
%Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by
%Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming)
%
%Code allows for multiple shocks/instruments
%Controls for serial correlation in the projection errors by including the
%previous-horizon disturbance (drawn within the Gibbs sampler) as a control
%Allows for BLP-IV estimation using a 2SLS Control Function (CF) approach
%
%Bayesian posterior bands are equal-tailed
%
%This monthly example has a single response variable (log industrial
%production) and a single shock series (the change in log TPU) that does
%not proxy for the response variable (proxy_first = 0), so the IRFs are
%unnormalized and there are no IV settings, sign restrictions, controls,
%block exogenous controls or dummies. All of these are available (see
%BLP_Gibbs_linear_NZ_run.m for the quarterly NZ application, which uses
%them) and documented in blp_defaults.m
%
%Set to run 25 burn-in and 475 additional draws (500 in total). Change to 1000 burn-in/3000 additional draws, as in the paper, or increase them for more precise bands.
%
%The estimation is in blp_estimate.m (any data and settings), the figures in
%blp_plot.m and the summary in blp_report.m. This script sets up the monthly
%example and calls them; BLP_Gibbs_linear_NZ_run.m is the paper's NZ
%application, with comments on every setting. Every setting below is a field of opts; any left
%out takes its default, and all settings and defaults are listed in
%blp_defaults.m. A misspelled option name stops with an error. results.txt
%ends with the settings that matter for the run.
%
% Code last updated by James Morley on 23 December 2026

clear all
close all
clc

addpath([pwd '/_func/'])

opts = struct();
opts.seed = 9999; %fix seed for replicability


%% IMPORT and SETUP DATA
data = xlsread('indpro_tpu.xlsx','indpro_tpu'); %columns: date, TPU, INDPRO, change in log TPU
time = data(:,1);
t1 = find(time==1960.08);
t2 = find(time==2026.74);

data = data(t1:t2,:);

endogenous_variables = log(data(:,3)); %log industrial production
var_names = {'Industrial production'}; %panel titles in the figures
var_units = {'log'}; %y-axis labels in the figures

shock_series = data(:,4); %change in log TPU
%shock_series = data(:,2); %TPU level

%No controls, block exogenous controls or dummies (the defaults)

opts.sign_asymmetry = false; %set to true to select the two-shock (expansionary vs contractionary) case; false keeps the single symmetric shock series -- matches the toggle in BLP_Gibbs_regimes_NZ_run.m. The shock is then split into its positive (contractionary) and negative (expansionary, normalized by -1) parts inside blp_estimate.m

opts.monthly = 1; %data frequency: 0 = quarterly (as in the NZ application), 1 = monthly. Switches the shape-prior hyperparameters (peak, base, gamma_lr) and the prior on extra lagged previous-horizon disturbances (mean_decay, scc_offset) to their recommended monthly values and the default h_max to 60 months (5 years) -- see GLOBAL SETTINGS and INFORMATIVE PRIORS below. All horizons (h_max, sign_lag, peak) are then in months.

opts.proxy_first = 0; %1 (default) if the shock series is a proxy/instrument for the FIRST response variable in endogenous_variables (e.g., the OCR in the NZ application) -- put the proxied variable first. Set to 0 if the shock series does not proxy for any response variable: basic (unnormalized) LP/BLP only, so normalize and iv must be 0, and the impact prior treats variable 1 like the other response variables

opts.iv = 0; %set to 1 to consider LP-IV
%A flat/diffuse prior on the first-stage can cause issues: with sign asymmetry, set at least minnesota_variance=1 below to keep BLP-IV close to LP-IV when other priors are left flat/diffuse -- this works by keeping the first-stage estimates well behaved.


%% GLOBAL SETTINGS
opts.p = 12; %number of lags to include in controls
%opts.h_max = 20;   %maximum horizon for IRFs (default 5 years: 20 quarters, or 60 months when monthly=1)
opts.normalize = 0; %set to 1 to rescale IRFs by initial impact on first outcome variable (e.g., OCR) if not using IV. Does not affect IV. Requires proxy_first=1
%opts.c_level = 0.68;%0.95; %coverage for confidence bands (default 0.68, or 0.99 when prior_only=1 to match the paper's prior-only comparison)
opts.ld = 1; %set to 1 to consider long differences specification
opts.ps = 1; %set to 1 to use Piger-Stockwell controls of first differences of response variable -- requires ld=1 and iv=0
opts.trend = 1; %1 includes a linear time trend with the intercept in every LP regression (as in the paper); 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences). Applies to the BLP and to the classical LP comparisons

opts.prior_only = 0; %set to 1 to simulate every draw from the prior instead of the data-conditioned posterior (GEN_BETA.m/GEN_SIG.m both then ignore the data entirely) -- e.g. to visualize what the informative priors above imply for the IRFs before seeing the data. Requires minnesota_variance=1 below (a proper, non-degenerate prior on the residual variance). Set monthly=1 above to see the prior implied by the monthly hyperparameters.


%% AUTOCORRELATION CORRECTION
opts.neweywest = 1; %set to 1 to use Newey-West standard errors for Classical LP, OLS otherwise
opts.ac = 1; %1 = control for serial correlation with the previous-horizon disturbance of the same variable (as in the paper); 0 = no control
    opts.scc_lags = 24; %number of lagged previous-horizon disturbances as controls (1 as in the paper). Old name: control_truncation. Here two years of monthly lags (12 were not enough to remove the serial correlation), with the monthly prior below. Keeping scc_lags at or below about h_max/2 leaves horizons h > scc_lags at which the remaining order-(scc_lags+1) serial correlation can be checked
opts.leads = 1; %set to 1 to control for leads and lags of MP shock or -1 to consider AR(p) correction


%% INFORMATIVE PRIORS FOR BLP ANALYSIS
%opts.uninformative = 1; %uncomment for the paper's uninformative prior (as in the Monte Carlo): sets smoothing=0, impact_prior=0, sign_lag=-1 and prior_iv=0 (remove those settings below, or it stops with an error), so only the priors on the residual variance and the serial correlation control stay proper. Not allowed with prior_only=1
opts.smoothing = 1; %set to 1 to estimate using changes in IRFs to impose smoothing shape prior, overrides minnesota_lr
    opts.lambda_smooth = 8; %set low to smooth IRFs -- kept the same across frequencies
    %Shape prior: quarterly gamma_lr = 0.99 (set low to place prior mean that
    %IRFs are zero in the long run, set to 1 for prior mean for diff is zero),
    %peak = 6 (prior on peak impact period of shock), base = 12. Monthly
    %(monthly=1), hard-coded since gamma_lr needed a manual rounding judgment
    %call:
    %peak: 3x the quarterly peak, to land on the same real-time point (18)
    %base: quarterly base scaled by sqrt(3), then rounded (12*sqrt(3)=20.8->20)
    %gamma_lr: quarterly gamma_lr^(1/3) matches its half-life in months
    %      (0.99^(1/3)=0.9967), rounded up a little further (0.999) so the
    %      5-year prior IRFs look similar in shape across frequencies
    %These are the defaults; uncomment to set them yourself:
    %opts.gamma_lr = 0.99;
    %opts.peak = 6;
    %opts.base = 12;

opts.minnesota_variance = 1; %set to 1 to put Minnesota like prior on variance of residual
    opts.lambda_var = 50; %9 (50) implies prior standard deviation of about 1 (0.23) if target mode is 1

opts.minnesota_controls=1; %set to 1 to put a prior on the coefficients on the lagged previous-horizon disturbances if ac=1
    opts.lambda_controls=(1/3); %prior standard deviation on lag 1 (the only lag when scc_lags=1, with prior mean 1); set low to shrink to prior mean over long horizons, 0.25 has more precise long horizon estimates, 0.5 removes all serial correlation
    %With scc_lags>1, lag j has prior mean mean_decay^(j-1) and standard
    %deviation lambda_controls*(1+scc_offset)/(j+scc_offset) -- see
    %_func/scc_prior_fcn.m. Defaults: quarterly mean_decay=0.75 and
    %scc_offset=0, i.e. (1/3)/j; monthly (monthly=1) mean_decay=0.9 and
    %scc_offset=2, i.e. 1/(j+2), the same as quarterly at lag 1 and
    %converging to the quarterly prior at matching horizons. Uncomment to
    %set them yourself:
    %opts.mean_decay = 0.9;
    %opts.scc_offset = 2;

opts.prior_iv=1; %set to 1 to impose a prior on first-stage instrument relationship to endogenous variable
    opts.iv_prior_mean=1;
    opts.iv_prior_var=0.5^2;

opts.impact_prior=0; %set to 1 to impose prior of norm_sign on initial effects of shock on policy variable
    opts.lambda_impact = 0.5; %set shrinkage on impact prior for the first (proxied) variable, e.g., the OCR in the NZ application
    opts.lambda_impact_others=15; %set shrinkage on impact priors for other variables, noting larger is less informative, but implies larger prior mean for IRFs when considering sign restrictions

opts.sign_lag=-1; %restrictions below bind for horizons h=0,...,sign_lag (0 = impact only); set to -1 for no sign restrictions
opts.sign_restrictions = -1; %used only if sign_lag >= 0: industrial production falls on impact after a rise in TPU. One entry per endogenous variable, in the column order of endogenous_variables: +1 = response non-negative, -1 = non-positive, 0 = unrestricted. Stated for a shock with norm_sign=+1 (here a rise in TPU) and flipped automatically for norm_sign=-1 (the other side under sign_asymmetry). In the NZ application (BLP_Gibbs_linear_NZ_run.m): OCR rises (truncated-normal TN+ impact prior; the restriction makes the others well-defined and never binds in the posterior draws for the NZ application), GDP and inflation fall, real TWI appreciates. Set to [] to fall back on the legacy restrictions hard-coded in GEN_BETA.m, which leave the OCR unrestricted.


%% ADVANCED / LEGACY OPTIONS (not needed for the paper's specifications; defaults shown)
%opts.scc_origin = 'same'; %'next' reproduces the code before Nov 2026, which with long differences (ld=1) used the previous-horizon disturbance from origin t+1 rather than t. Levels unaffected
%opts.scc_control = 'disturbance'; %'projection_error' controls for the previous-horizon projection error u^{(h-1)} instead of the disturbance (the alternative in the paper's footnote)
%opts.minnesota_lr = 0; %1 puts a Minnesota-like prior on IRFs at longer horizons (overridden by smoothing=1)
%opts.lambda_irf = 30;
%opts.minnesota_lags = 0; %1 puts a Minnesota-like prior on coefficients on lagged variables (can then consider larger p)
%opts.lambda_lags = 1;
%opts.horizon_expand = 0; %1 if the target mode of the residual variance increases with horizon


%% Bayesian LP using Gibbs
opts.N0 = 25;       %NUMBER OF DRAWS TO LEAVE OUT (burn-in; 1000 in the paper)
opts.MM = 475;       %NUMBER OF DRAWS AFTER BURN-IN (3000 in the paper)


%% ESTIMATE, REPORT AND PLOT
est = blp_estimate(endogenous_variables, shock_series, opts); %classical LP and BLP
blp_report(est); %summary in results.txt and the Command Window
blp_plot(est, var_names, var_units); %figures
