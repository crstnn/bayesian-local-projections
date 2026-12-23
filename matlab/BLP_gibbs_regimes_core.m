function out = BLP_gibbs_regimes_core(endogenous_variables, shock_series, regime_indicator, opts)
%BLP_GIBBS_REGIMES_CORE  Function-ized Gibbs(+Metropolis-Hastings)-sampling
%   nonlinear BLP core, refactored from BLP_Gibbs_fixed_regimes_NZ_slow.m and
%   BLP_Gibbs_MH_regimes_NZ_slow.m (Javed and Morley, "Diminishing Monetary
%   Potency under Fiscal Dominance"). One function covers both scripts,
%   selected by opts.estimate_threshold:
%
%     opts.estimate_threshold = false (default) -> FIXED REGIMES:
%       logistic_gamma and threshold_level are constant for the whole run,
%       exactly as in BLP_Gibbs_fixed_regimes_NZ.m.
%
%     opts.estimate_threshold = true -> the threshold is drawn every sweep,
%       by the sampler chosen in opts.threshold_sampler (below): 'collapsed'
%       (partially collapsed Griddy Gibbs, used for the paper's results),
%       'griddy', or 'mh'. The 'mh' option is a random-walk-t
%       Metropolis-Hastings step, kept as a template for estimating other
%       parameters (e.g. the smoothing parameter) by MH. With 'mh', the
%       threshold is updated every draw
%       exactly as in the ACTIVE code path of BLP_Gibbs_MH_regimes_NZ.m
%       ("Just threshold estimation, with fixed smoothing parameter" --
%       logistic_gamma stays fixed at opts.logistic_gamma throughout).
%       That script also carries a commented-out "joint threshold AND
%       smoothing-parameter" variant and a commented-out independence-
%       chain (rather than random-walk) proposal; NEITHER is ported here,
%       since neither was active in the source (both were commented out
%       there too) -- porting a live-but-unused code path only adds risk
%       without anything to validate it against. Add it on top of this if
%       you need it later.
%
%     opts.threshold_sampler (only read when opts.estimate_threshold==true; default 'mh')
%       -> 'mh' keeps the random-walk-t Metropolis step described just
%       above, byte-identical to before this option existed. 'griddy'
%       replaces it with an exact (up to discretization) draw from the
%       threshold's full conditional posterior on a fixed grid of
%       opts.griddy_ngrid (default 2000 -- coarser grids, e.g. 200, were
%       found to work poorly, piling all mass onto one or two grid
%       points) points spanning
%       [threshold_lower,threshold_upper] -- every candidate's ordinate is
%       evaluated using that sweep's already-drawn beta/sigma (same as the
%       "_star" evaluation the random-walk step already did for its one
%       proposal, just for every grid point instead of one), so there's no
%       accept/reject step or acceptance rate to tune; out.accept is NaN in
%       this mode, same as the opts.estimate_threshold==false case. Intended for when the
%       tight a0_beta/b0_beta prior plus a likelihood that's sharply peaked
%       (or piles up right at the trimmed [threshold_lower,threshold_upper]
%       edges) leaves the random-walk step's acceptance rate too low to mix
%       well in a reasonable number of draws.
%       'collapsed' is the same grid draw, except that each (h,i)
%       regression's own coefficients are INTEGRATED OUT (closed form,
%       given that regression's residual variance and its normal prior)
%       instead of held fixed at this sweep's draw -- see "NOTE ON THE
%       COLLAPSED THRESHOLD SAMPLER" below. Grid size opts.collapsed_ngrid
%       (default 300).
%       opts.grid_spacing ('level' or 'percentile') sets how the grid is
%       laid out: 'level' (the default for 'griddy', unchanged from before)
%       spaces candidates evenly in the units of the transition variable;
%       'percentile' (the default for 'collapsed') spaces them evenly in
%       its empirical percentiles -- the scale the a0_beta/b0_beta prior is
%       on -- so candidates are dense around the middle of the data, where
%       the posterior is, and sparse in the tails. Each candidate's draw
%       probability is then weighted by the width of the interval it
%       represents (trapezoid rule), so the grid still discretizes the same
%       continuous posterior density; with evenly spaced candidates every
%       width is the same, which is why 'level' needs no weights.
%       With opts.threshold_prior_space = 'percentile' (the default), the
%       prior mass of each candidate is instead the Beta density at its
%       interpolated percentile times the width, in percentile terms, of
%       the interval it represents -- a Beta (or, for a flat prior,
%       uniform) prior literally on the percentile; 'level' gives the
%       earlier version described above.
%       For 'griddy' and 'collapsed', out.threshold_grid and
%       out.threshold_grid_prob also return the grid and the average (over
%       post-burn-in draws) of each sweep's normalized grid probabilities
%       (probability MASS per candidate -- divide by out.threshold_grid_width
%       for a density, which matters with grid_spacing='percentile') --
%       a Rao-Blackwellized estimate of the threshold's posterior on that
%       grid, which shows multimodality directly rather than only through
%       the draws.
%
%   NOTE ON THE REGIME-DIFFERENCE PRIOR (opts.lambda_regime_diff)
%   By default every non-shock coefficient (trend, block-exogenous
%   controls, lags, lagged shocks) gets an essentially flat N(0,1e10) prior
%   independently in each regime. With the threshold estimated, that makes
%   its marginal posterior dominated by how well-identified the regime
%   differences are at each candidate threshold (the -1/2*log|X'X| part of
%   the integrated likelihood swings by thousands of log points across the
%   threshold grid), pushing it toward splits where one regime has few
%   observations. Setting opts.lambda_regime_diff to a finite value adds
%   an extra prior on the DIFFERENCE between the two regimes' coefficients
%   for each such regressor j: beta0_j - beta1_j ~ N(0, D_j), with
%   D_j = lambda_regime_diff^2 * sige2(i) / var(x_j), i.e. lambda_regime_diff
%   is the prior SD of how much more (in residual SDs of variable i) a
%   one-SD move in regressor j shifts the outcome in one regime than the
%   other. The common level of each coefficient stays flat. The shock
%   coefficients (whose regime differences are the object of interest,
%   with their own impact/smoothing priors) and the intercept stay free to
%   differ by regime. AC controls, leads and dummies are not regime-split
%   to begin with. This makes the prior precision non-diagonal for those
%   coefficients -- passed to GEN_BETA as its optional fus input, and
%   handled in closed form by the collapsed threshold step.
%
%   NOTE ON THE COLLAPSED THRESHOLD SAMPLER
%   With 'griddy' (and 'mh'), the threshold is drawn conditional on this
%   sweep's coefficient draws, and those coefficients were themselves drawn
%   given the current threshold, so they are fitted to the current regime
%   split. When the threshold posterior has more than one well-supported
%   region, that conditional is concentrated so tightly around the current
%   value that the chain never leaves the region it starts in (seen in
%   practice for cyclical debt: chains started at 0 and at the median stayed
%   about 70 posterior SDs apart). 'collapsed' instead draws the threshold
%   from p(threshold | sig2, data) with each regression's coefficients
%   integrated out, so the coefficients no longer hold the threshold in
%   place. For each grid candidate tau and each (h,i), x*beta is rewritten
%   as [xb, Z]*[beta1; gamma] + (F0(tau).*xb)*(beta0-beta1), so only one
%   block of columns depends on tau; the [xb, Z] part of the posterior
%   precision is factored once per (h,i) and only a Schur complement of
%   size n_x is factored per candidate.
%   To keep that blocked step valid (partially collapsed Gibbs, van Dyk and
%   Park, 2008, JASA), each (h,i) draws its coefficients FIRST (given the
%   new threshold and the residual variance used in the threshold step) and
%   only then its residual variance -- the reverse of the 'mh'/'griddy'
%   order. Two things are still conditioned on rather than integrated out,
%   exactly as the coefficient steps themselves already do: the previous
%   horizon's IRF level (which enters both the smoothing prior mean and the
%   smoothing adjustment to y) and, with ac==1, the earlier horizons'
%   residuals used as serial-correlation controls. Integrating those out
%   too would require a joint (non-Gaussian, because of the residual
%   controls) integral across horizons. The sign restrictions in GEN_BETA
%   (sign_lag) are also not reflected in the integrated likelihood -- their
%   threshold-dependent truncation probability is ignored, which only
%   affects the h<=sign_lag regressions for i=2..4.
%
%   Both source scripts are ~1500-1750 lines that are >95% identical --
%   diffing them line-for-line is how this shared core was designed: the
%   entire "for h / for i" Gibbs body (x construction, priors, GEN_SIG/
%   GEN_BETA, bookkeeping) is byte-for-byte the same text in both scripts,
%   with the MH script *additionally* computing a parallel "_star" version
%   of everything against a proposed threshold, accumulating a
%   log-likelihood for both versions across the full h/i sweep, then doing
%   ONE Metropolis accept/reject after that sweep completes -- the
%   threshold is common to every (h,i) within a draw, so the MH decision
%   is made once per draw, not once per (h,i).
%
%   THE KEY PRECOMPUTE INSIGHT FOR THIS MODEL: x is built as
%   [F_0.*x_raw, F_1.*x_raw], where x_raw (shock + const + trend +
%   block-exog + lags + controls, following the same ps==0/ps==1
%   branching as the linear code's BLP_gibbs_core.m) does NOT depend on
%   the threshold or smoothing parameter at all -- only F_0/F_1 (the
%   logistic regime weights) do. So:
%     - x_raw, the AC/leads/dummies tail, and y (pre-smoothing-adjustment)
%       are exactly as draw-invariant here as x_base/x_tail/y_base are in
%       BLP_gibbs_core.m, and are precomputed once per (h,i) below,
%       regardless of opts.estimate_threshold.
%     - When opts.estimate_threshold==false, logistic_gamma/threshold_level never change,
%       so F_0/F_1 -- and therefore the fully doubled x itself -- are ALSO
%       draw-invariant, and get precomputed once per (h,i), exactly like
%       BLP_gibbs_core.m's precompute_x fast path.
%     - When opts.estimate_threshold==true, the current threshold can change every draw
%       (on acceptance) and the PROPOSED threshold is a brand-new random
%       draw every single g, so the doubled x/x_star genuinely cannot be
%       cached across draws. What still gets precomputed is x_raw itself
%       (the expensive part -- the nested lags/controls/block-exog
%       horzcat loop); at runtime each draw only needs a cheap elementwise
%       F_0.*x_raw / F_1.*x_raw multiply-and-concatenate for BOTH the
%       current and proposed threshold, instead of rebuilding x_raw from
%       the underlying data columns from scratch (h_max+1)*N*2 times
%       (once for x, once for x_star) on every one of the tens of
%       thousands of draws this sampler needs to get a usable number of
%       post-burn-in draws out of a Metropolis step with a low acceptance
%       rate.
%
%   Inputs
%     endogenous_variables : T x N matrix
%     shock_series          : T x k matrix (k=2 in the NZ setup: the
%                              positive/contractionary and negative/
%                              expansionary shock columns)
%     regime_indicator      : T x 1 vector, the ALREADY STANDARDIZED
%                              transition variable (wrapper divides by its
%                              own std dev before calling this, exactly as
%                              both original scripts do before their
%                              first CLP call)
%     opts                  : struct of settings; see DEFAULTS below
%
%   Output (struct)
%     out.irfmm/out.irfdiffmm   : MM x (2*k*N*(h_max+1)) draws, laid out
%                                 exactly as irfmm/irfdiffmm in the
%                                 original scripts (for each (h,i), in
%                                 h-outer/i-inner order: k regime-0 IRF
%                                 entries then k regime-1 IRF entries,
%                                 i.e. betag(1:k) then betag(n_x+1:n_x+k))
%     out.sc_orders             : [1, L+1, L+4], the orders of serial
%                                 correlation reported for L lagged
%                                 previous-horizon disturbances ([1 2 5] in
%                                 the baseline)
%     out.corrmm/out.corr2mm/out.corr5mm : MM x N*(h_max+1), serial correlation of orders sc_orders (1st/2nd/5th in the baseline), residual
%                                 serial correlation, same as the original
%     out.corrhmm               : MM x (h_max+1), average absolute
%                                 cross-variable correlation of residuals
%                                 at each horizon, same formula as
%                                 BLP_gibbs_linear_core.m's out.corrhmm
%     out.thresholdmm           : MM x 1 post-burn-in threshold draws
%                                 (opts.estimate_threshold==true only; empty otherwise)
%     out.thresholdmm_all       : CAPN x 1, EVERY draw's threshold incl.
%                                 burn-in (opts.estimate_threshold==true only; matches the
%                                 original's thresholdmm_all, recorded
%                                 before the g>N0 burn-in check)
%     out.accept                : scalar count of accepted MH proposals
%                                 (opts.estimate_threshold==true && opts.threshold_sampler==
%                                 'mh' only; NaN otherwise, including the
%                                 opts.threshold_sampler=='griddy' case)
%     out.Bayes_irfs/_median/_lower/_upper : (h_max+1) x (2*k*N) posterior
%                                 summary of the UNNORMALIZED irfmm (same
%                                 caveat as BLP_gibbs_core.m: the wrapper
%                                 still does its own normalize step and
%                                 final moments_fcn call on top of this)

%% Settings -- every default is in blp_defaults.m (model 'regimes'), shared with
%  blp_regimes_estimate.m. Before December 2026 the core had its own defaults;
%  those that changed for direct callers that leave them out are
%  estimate_threshold (false -> true), threshold_sampler ('mh' -> 'collapsed'),
%  collapsed_ngrid (300 -> 150), a0_beta/b0_beta (1500 -> 100),
%  threshold_loglik_horizons (0:h_max -> 0), lambda_regime_diff (Inf -> 4),
%  verbose (false -> true): the paper's nonlinear baseline.
if isfield(opts,'mh')
    error('opts.mh has been renamed opts.estimate_threshold -- set that instead.');
end
o = blp_defaults(opts, size(endogenous_variables,1), [], 'regimes');
coder.varsize('Bayes_irfs','Bayes_irfs_lower','Bayes_irfs_median','Bayes_irfs_upper','betagl','irfdiffmm','prmtr_lag_store','sr_i','thresholdmm','thresholdmm_all','x','x_other_lags','x_star','xb','xt',[Inf Inf]); %MATLAB Coder: arrays grown in loops (no effect in MATLAB)
coder.varsize('threshold_grid','threshold_grid_p','threshold_grid_prob','threshold_grid_width',[Inf 1],[1 0]);
coder.varsize('threshold_sampler','grid_spacing',[1 Inf],[0 1]);
controls                 = o.controls;
block_exogenous_controls = o.block_exogenous_controls;
norm_sign                = getopt(opts,'norm_sign',ones(size(shock_series,2),1));

p_max = o.p;
h_max = o.h_max;
c_level = o.c_level;
ld = o.ld;
ps = o.ps;
trend = o.trend; %1 (default) includes a linear time trend with the intercept in every LP regression; 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences)
if ps == 1 && ld ~= 1
    error('ps=1 (Piger-Stockwell specification) requires ld=1 -- see the ps note where this option is set in the calling script. Set opts.ld=1, or opts.ps=0.');
end

neweywest          = o.neweywest; % unused on the Gibbs/MH path itself, kept for the CLP_* initial-value calls below
ac                 = o.ac;
if ~(isequal(ac,0) || isequal(ac,1)), error('opts.ac must be 1 (previous-horizon control for serial correlation, as in the paper) or 0 (no control).'); end
control_truncation = o.scc_lags; %number of lagged previous-horizon disturbances (opts.scc_lags; old name control_truncation)
scc_offset         = o.scc_offset; %0 quarterly, 2 monthly (see _func/scc_prior_fcn.m)
leads              = o.leads;

minnesota_lr = o.minnesota_lr;
lambda_irf   = o.lambda_irf;

smoothing     = o.smoothing;
lambda_smooth = o.lambda_smooth;
gamma_lr      = o.gamma_lr;
peak          = o.peak;
base          = o.base;

minnesota_lags = o.minnesota_lags;
lambda_lags    = o.lambda_lags;

minnesota_variance = o.minnesota_variance;
lambda_var         = o.lambda_var;
horizon_expand     = o.horizon_expand;

minnesota_controls = o.minnesota_controls;
lambda_controls    = o.lambda_controls;
mean_decay         = o.mean_decay;

impact_prior         = o.impact_prior;
lambda_impact        = o.lambda_impact;
proxy_first          = o.proxy_first; %1 = the shock series is a proxy for the FIRST endogenous variable (e.g., the policy rate), so the impact prior centres that variable's impact response on norm_sign with lambda_impact; 0 = no proxied variable, so variable 1 gets the same weak impact prior (mean 0, lambda_impact_others) as all other variables (as in BLP_gibbs_linear_core.m)
lambda_impact_others = o.lambda_impact_others;

sign_lag = o.sign_lag;
sign_restrictions = o.sign_restrictions; %N-by-1, one entry per endogenous variable: +1 = response non-negative, -1 = non-positive, 0 = unrestricted, for h<=sign_lag (stated for norm_sign=+1, flipped for norm_sign=-1; applied in both regimes). Empty = legacy NZ restrictions hard-coded in GEN_BETA.m

%Regime-difference shrinkage prior (see "NOTE ON THE REGIME-DIFFERENCE
%PRIOR" in the header): prior SD, in standardized units, of the difference
%between the two regimes' coefficients on each non-shock regressor except
%the intercept. Default 4 (blp_defaults.m); Inf switches it off.
lambda_regime_diff = o.lambda_regime_diff;
regime_diff_intercept = o.regime_diff_intercept; %true also puts the regime-difference prior on the INTERCEPT: beta0_int - beta1_int ~ N(0, lambda_regime_diff^2*sige2(i)), i.e. a prior SD of lambda_regime_diff residual SDs. With the intercept's flat N(0,1e10) prior in each regime (the default, false), the integrated likelihood used by the collapsed threshold step rewards emptying a regime by roughly 0.5*log(1e10*n) per regression (a Lindley/Bartlett effect), pulling the threshold towards the edge of its range unless the threshold prior is tight. The common level of the intercept stays flat either way.

prior_only = o.prior_only; %true simulates every draw from the prior (GEN_BETA/GEN_SIG both ignore the data, and an estimated threshold is drawn from its prior alone) instead of the data-conditioned posterior -- see GEN_BETA.m/GEN_SIG.m. Requires minnesota_variance==1 (a proper, non-degenerate prior on the residual variance); v0=0,d0=0 (the minnesota_variance==0 default) is an improper prior and will produce NaN/Inf draws here.
if prior_only && minnesota_variance == 0
    warning('BLP_gibbs_regimes_core:improperPriorOnVariance', ...
        'opts.prior_only=true with opts.minnesota_variance=0 uses an improper (v0=0,d0=0) prior on the residual variance -- GEN_SIG will produce NaN/Inf draws. Set opts.minnesota_variance=1 for a proper prior when simulating from the prior.');
end

%% Regime / threshold-estimation settings
estimate_threshold = o.estimate_threshold;

% logistic_gamma is always a fixed number in the code path implemented
% here: when estimate_threshold==false it's the whole model's (fixed) steepness; when
% estimate_threshold==true it's the fixed companion to the MH-estimated threshold (the
% "Just threshold estimation, with fixed smoothing parameter" branch of
% the original MH script -- logistic_gamma_fixed there).
logistic_gamma  = o.logistic_gamma;
% threshold_level: estimate_threshold==false -> the fixed threshold for
% the whole run. estimate_threshold==true -> the threshold used for the
% classical-LP initial values below, and the starting value of the
% threshold draws.
if isempty(o.threshold_level), threshold_level = median(regime_indicator); else, threshold_level = o.threshold_level(1); end %direct callers normally pass it (standardized units)

%MATLAB Coder: defined on every path (set below when the threshold is estimated)
threshold_lower = 0; threshold_upper = 0; proposal_scale = 0; t_nu = 0;
a0_beta = o.a0_beta; b0_beta = o.b0_beta; prior_on_percentile = false;
threshold_loglik_weight = 1; threshold_loglik_horizons = 0; coder.varsize('threshold_loglik_horizons',[1 Inf],[0 1]);
threshold_sampler = 'none'; use_grid = false; collapsed = false; griddy_ngrid = 0; grid_spacing = '';
threshold_grid = zeros(0,1); threshold_grid_p = zeros(0,1); threshold_grid_width = zeros(0,1);
weight_grid_by_width = false; threshold_grid_prctile = zeros(0,1); griddy_logprior = zeros(0,1); threshold_grid_prob_sum = zeros(0,1);
coder.varsize('threshold_grid_prctile','griddy_logprior','threshold_grid_prob_sum',[Inf 1],[1 0]);
if estimate_threshold
    if isempty(o.threshold_lower), threshold_lower = prctile(regime_indicator,0); else, threshold_lower = o.threshold_lower(1); end
    if isempty(o.threshold_upper), threshold_upper = prctile(regime_indicator,100); else, threshold_upper = o.threshold_upper(1); end
    % The original carries proposal_scale/cov_p as 2-vectors/2x2 matrices
    % to also support the commented-out joint threshold+gamma variant.
    % Since only the single-threshold branch is implemented here,
    % proposal_scale is just the scalar that mattered (cov_p(1,1) there).
    proposal_scale = o.proposal_scale;
    t_nu           = o.t_nu;
    a0_beta        = o.a0_beta;
    b0_beta        = o.b0_beta;
    % Prior space: 'percentile' (default) puts the Beta prior (Beta(1,1) =
    % uniform for a flat prior) literally on the threshold's percentile in
    % the transition variable, interpolating between the sorted data;
    % 'level' (the paper's results before December 2026) uses the Beta
    % density at the threshold's empirical percentile as a density over the
    % threshold's value, which leans towards regions where the data are
    % sparse and makes a flat prior uniform over the value
    if ~any(strcmp(o.threshold_prior_space,{'percentile','level'}))
        error('opts.threshold_prior_space must be ''percentile'' or ''level'' (got ''%s'').', o.threshold_prior_space);
    end
    prior_on_percentile = strcmp(o.threshold_prior_space,'percentile');
    % Threshold likelihood across horizons. Every (h,i) regression contributes to the
    % threshold's likelihood, and the factorized likelihood treats them as independent,
    % although the same shocks enter the equations for every horizon (at shifted forecast
    % origins). Summing them therefore counts the same information up to h_max+1 times and
    % can make the threshold posterior far too precise.
    %   threshold_loglik_weight   (default 1): multiplies the summed log likelihood in the
    %       threshold step only, e.g. 1/(h_max+1) for a composite-likelihood-style correction.
    %   threshold_loglik_horizons (default 0:h_max): horizons whose regressions enter the
    %       threshold step, e.g. 0 to use only the impact (one-step) regressions -- a "cut"
    %       in which the longer-horizon regressions do not feed back into the threshold.
    % The defaults reproduce the paper's sampler exactly.
    threshold_loglik_weight   = o.threshold_loglik_weight;
    threshold_loglik_horizons = o.threshold_loglik_horizons;

    % threshold_sampler=='griddy': exact discretized draw from the full
    % conditional instead of the random-walk-t proposal/accept-reject above
    % (see the header note on opts.threshold_sampler). threshold_grid and
    % its prior ordinates are fixed for the whole run, so both are computed
    % once here rather than every draw.
    threshold_sampler = o.threshold_sampler;
    if ~any(strcmp(threshold_sampler,{'mh','griddy','collapsed'}))
        error('opts.threshold_sampler must be ''mh'', ''griddy'' or ''collapsed'' (got ''%s'').', threshold_sampler);
    end
    use_grid  = ~strcmp(threshold_sampler,'mh');      % 'griddy' or 'collapsed': both draw the threshold from a fixed grid
    collapsed = strcmp(threshold_sampler,'collapsed'); % integrate each regression's coefficients out of the grid likelihood
    if use_grid
        if collapsed
            griddy_ngrid = o.collapsed_ngrid; %the collapsed conditional is far smoother than griddy's (no coefficient lock-in), so a much coarser grid suffices -- and each candidate costs an n_x-by-n_x Cholesky per (h,i)
        else
            griddy_ngrid = o.griddy_ngrid;
        end
        grid_spacing = o.grid_spacing;
        if isempty(grid_spacing)
            if collapsed
                grid_spacing = 'percentile';
            else
                grid_spacing = 'level';
            end
        end
        threshold_grid_p = []; %interpolated percentile of each candidate ('percentile' spacing only)
        if strcmp(grid_spacing,'level')
            threshold_grid = linspace(threshold_lower,threshold_upper,griddy_ngrid)'; %griddy_ngrid x 1
        elseif strcmp(grid_spacing,'percentile')
            %Evenly spaced in empirical percentiles: invert the empirical
            %CDF by linear interpolation through the sorted data (p=0 -> min,
            %p=1 -> max), over the percentile range [threshold_lower,
            %threshold_upper] covers, then drop any duplicate candidates
            %(tied data values) so every candidate has a positive width
            zs = sort(regime_indicator(:));
            pz = linspace(0,1,numel(zs))';
            p_lo = max(0, mean(zs < threshold_lower));
            p_hi = min(1, mean(zs <= threshold_upper));
            threshold_grid_p = linspace(p_lo,p_hi,griddy_ngrid)';
            threshold_grid = interp1(pz, zs, threshold_grid_p);
            threshold_grid = min(max(threshold_grid,threshold_lower),threshold_upper);
            [threshold_grid, i_unique] = unique(threshold_grid);
            threshold_grid_p = threshold_grid_p(i_unique);
            griddy_ngrid   = numel(threshold_grid);
        else
            error('opts.grid_spacing must be ''level'' or ''percentile'' (got ''%s'').', grid_spacing);
        end
        %Guard: the candidate range can collapse to a single value, e.g., with a
        %flat prior when the transition variable has so many repeated values
        %that its 10th and 90th percentiles coincide (reported by Cristian Corrado)
        if griddy_ngrid < 2 || threshold_grid(end) <= threshold_grid(1)
            error('BLP:degenerateThresholdGrid', ['The threshold search range collapses to a single value (%g), ' ...
                'e.g., because the transition variable has many repeated values. Use the informative (Beta) ' ...
                'prior on the threshold or impose a fixed threshold instead.'], threshold_grid(1));
        end
        %Width of the interval each candidate represents (trapezoid rule:
        %half the distance to each neighbour) -- constant for 'level'
        threshold_grid_width = zeros(griddy_ngrid,1);
        threshold_grid_width(2:end-1) = (threshold_grid(3:end)-threshold_grid(1:end-2))/2;
        threshold_grid_width(1)       = (threshold_grid(2)-threshold_grid(1))/2;
        threshold_grid_width(end)     = (threshold_grid(end)-threshold_grid(end-1))/2;
        weight_grid_by_width = strcmp(grid_spacing,'percentile'); %'level' keeps exactly the old draw probabilities (equal widths, so the weights would cancel anyway)
        threshold_grid_prctile = zeros(griddy_ngrid,1);
        for gi = 1:griddy_ngrid
            threshold_grid_prctile(gi) = sum(regime_indicator<threshold_grid(gi))/length(regime_indicator);
        end
        griddy_logprior = log(dist_beta(threshold_grid_prctile,a0_beta,b0_beta)); %griddy_ngrid x 1, same a0_beta/b0_beta prior as the 'mh' path above
        %threshold_prior_space: 'level' (default, as in the paper's results)
        %uses the Beta density at each candidate's empirical percentile as a
        %density over the threshold's value; 'percentile' puts the Beta (or
        %uniform) prior literally on the percentile: Beta density at each
        %candidate's interpolated percentile, times the width in percentile
        %terms of the interval it stands for
        if prior_on_percentile
            if isempty(threshold_grid_p) %'level' grid: interpolated percentile of each candidate
                threshold_grid_p = prctile_interp_fcn(regime_indicator, threshold_grid);
            end
            threshold_grid_pwidth = zeros(griddy_ngrid,1);
            threshold_grid_pwidth(2:end-1) = (threshold_grid_p(3:end)-threshold_grid_p(1:end-2))/2;
            threshold_grid_pwidth(1)       = (threshold_grid_p(2)-threshold_grid_p(1))/2;
            threshold_grid_pwidth(end)     = (threshold_grid_p(end)-threshold_grid_p(end-1))/2;
            griddy_logprior = log(dist_beta(threshold_grid_p,a0_beta,b0_beta)) + log(threshold_grid_pwidth); %prior mass per candidate
        end
    end
end

if ~estimate_threshold
    threshold_sampler = 'none'; use_grid = false; collapsed = false;
end

N0 = o.N0;
MM = o.MM;
CAPN = N0 + MM;

verbose       = o.verbose;
print_every   = o.print_every;
show_progress = o.show_progress; %independent of verbose (which also gates the confidence-band/correlation-between-draws dumps in the *_replication.m scripts) -- always prints "draw g of CAPN" to the command window every print_every draws, diary-toggled below so it's never written into replication_results.txt while a diary log is active

%% Derived sizes
T = length(endogenous_variables);
N = size(endogenous_variables,2);
if ~isempty(sign_restrictions)
    sign_restrictions = sign_restrictions(:);
    if numel(sign_restrictions)~=N || any(~ismember(sign_restrictions,[-1 0 1]))
        error('opts.sign_restrictions must have one entry per endogenous variable (N=%d), each equal to -1, 0, or 1.',N);
    end
end
k = size(shock_series,2);

%% Classical LP for initial values (unnormalized point estimates only)
% Uses `threshold_level` (the fixed threshold, or the starting value when
% the threshold is estimated).
[dummies_all, dummy_eq] = dummy_setup_fcn(o.dummies, o.dummy_equations, o.dummies1, o.dummies2, T, N); %dummies and which equations they enter
[~, ~, prmtr_point_store] = CLP_logistic_smoothing_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,dummies_all,dummy_eq,norm_sign,regime_indicator,logistic_gamma,threshold_level,h_max,p_max,neweywest,ld,leads,ps,trend);

if smoothing == 1
    [~, ~, prmtr_point_store] = CLP_logistic_smoothing_diff_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,dummies_all,dummy_eq,norm_sign,regime_indicator,logistic_gamma,threshold_level,h_max,p_max,neweywest,ld,leads,ps,trend);
end

[sige2,~] = ARp_fcn(endogenous_variables,4,dummies_all,dummy_eq,ld);

%% Storage
p = p_max;

prmtr_lag_store = zeros(N*(h_max+1),size(prmtr_point_store,2));
if ac==1
    prmtr_lag_store = [prmtr_lag_store,zeros(N*(h_max+1),control_truncation)];
end
prmtr_level_store = []; leads_lag_store = []; coder.varsize('prmtr_level_store','leads_lag_store',[Inf Inf]); %MATLAB Coder: defined on every path
if smoothing==1
    prmtr_level_store = prmtr_lag_store;
end
if leads==1
    leads_lag_store = zeros(N*(h_max+1)*k,k*p); %k*p columns: with k>1 shock series (e.g., sign asymmetry), up to k*min(p,h) columns are stored per row (was p, which MATLAB silently grew; results unaffected)
end
%Dummies: dummies_all (T x d) and dummy_eq (N x d logical, which equations
%each dummy enters) from dummy_setup_fcn.m above; draws of their
%coefficients are kept by horizon and equation for the next sweep
has_dummies = any(dummy_eq,2); %N x 1
dummies_lag_store = zeros(h_max+1,size(dummies_all,2),N);

irfmm   = zeros(MM, 2*k*N*(h_max+1));
%Orders of serial correlation reported: 1st, plus L+1 and L+4 for L lagged
%previous-horizon disturbances ([1 2 5] in the baseline with L = 1)
if ac == 1
    L_sc = min(control_truncation, h_max);
else
    L_sc = 1;
end
sc_orders = [1, L_sc+1, L_sc+4];
if ~isempty(o.sc_orders) %diagnostic orders set by the user (e.g., [1 2 5] to compare runs with different numbers of lags)
    sc_orders = o.sc_orders(:)';
end

corrmm  = zeros(MM, N*(h_max+1));
corr5mm = zeros(MM, N*(h_max+1));
corr2mm = zeros(MM, N*(h_max+1));
corrhmm = zeros(MM, h_max+1);
if smoothing == 1
    irfdiffmm = zeros(MM, 2*k*N*(h_max+1));
else
    irfdiffmm = [];
end

sig2_store = zeros(N*(h_max+1),1); %MATLAB Coder: defined on every path (used only by the collapsed sampler)
if estimate_threshold
    thresholdmm     = zeros(MM,1);
    thresholdmm_all = zeros(CAPN,1);
    if use_grid
        accept = NaN; %not applicable -- griddy/collapsed always draw a fresh exact value, there's no accept/reject step to count
        threshold_grid_prob_sum = zeros(griddy_ngrid,1); %running sum of each post-burn-in sweep's normalized grid probabilities (Rao-Blackwellized threshold posterior)
    else
        accept = 0;
    end
    if collapsed
        sig2_store = zeros(N*(h_max+1),1); %each (h,i)'s residual variance from the previous sweep -- the coefficients are drawn given it FIRST (see the collapsed-sampler note in the header)
    end
else
    thresholdmm = [];
    thresholdmm_all = [];
    accept = NaN;
end

%% Precompute the parts of x (and of y) that do not vary across draws

p_run = p_max + (ld==1);
% scc_origin (default 'same'): projection origin of the previous-horizon
%   disturbance used as the serial correlation control when ld=1. 'same' uses
%   eps^{(h-1)}_{t+h-1} from the same origin t, as in the paper. 'next' reproduces
%   the code before November 2026, in which a storage offset meant that, with
%   long differences only, the control was eps^{(h-1)}_{t+h} from origin t+1.
%   Levels (ld=0) are unaffected: both settings give the same-origin control.
scc_origin = o.scc_origin;
if ~any(strcmp(scc_origin,{'same','next'})), error('opts.scc_origin must be ''same'' or ''next''.'); end
scc_shift = double(ld==1 && strcmp(scc_origin,'same'));   % extra rows before the stored disturbances
errors_rows = T - (ld==1) + scc_shift;                    % 'same': T rows; 'next' (legacy): T-(ld==1)

x_raw_base    = repmat({zeros(0,0)}, h_max+1, N);
U_xb          = repmat({zeros(0,0)}, h_max+1, N); %only filled for threshold_sampler=='collapsed', at threshold_loglik_horizons
fus_base      = repmat({zeros(0,1)}, h_max+1, N); %regime-difference prior precision per regressor (all zero unless opts.lambda_regime_diff is finite)
x_tail_regime = repmat({zeros(0,0)}, h_max+1, N);
y_base        = repmat({zeros(0,1)}, h_max+1, N);
n_x_precomp   = zeros(h_max+1, N);
x_base  = repmat({zeros(0,0)}, h_max+1, N); %MATLAB Coder: created on every path, every element defined (filled only when the threshold is fixed)
F0_base = repmat({zeros(0,1)}, h_max+1, N);
F1_base = repmat({zeros(0,1)}, h_max+1, N);

b0_v_base = repmat({zeros(0,0)}, h_max+1, N);
b0_m_base = repmat({zeros(0,1)}, h_max+1, N);

for hh = 0:h_max
    for ii = 1:N

        pp = p_run;

        if ld == 1
            y_base{hh+1,ii} = endogenous_variables(pp+1+hh:T,ii)-endogenous_variables(pp+1-1:T-hh-1,ii);
        else
            y_base{hh+1,ii} = endogenous_variables(pp+1+hh:T,ii);
        end

        xb=[shock_series(pp+1:T-hh,1:k),ones(T-pp-hh,1),repmat((1:1:T-pp-hh)',1,trend)];
        if ~isequal(block_exogenous_controls,0)
            xb=[xb,block_exogenous_controls(pp+1:T-hh,:)];
            if ld == 1 && ps == 0
                xb(:,size(xb,2)-size(block_exogenous_controls,2)+1:size(xb,2))=block_exogenous_controls(pp+1:T-hh,:)-block_exogenous_controls(pp:T-hh-1,:);
            end
        end

        x_other_lags = [];
        jj=1;
        while jj <= p_max
            if ps == 0
                xb=[xb,endogenous_variables(pp+1-jj:T-hh-jj,:)];
            end
            if ld == 1
                if ps == 1
                    xb=[xb,endogenous_variables(pp+1-jj:T-hh-jj,ii)-endogenous_variables(pp-jj:T-hh-1-jj,ii)];
                else
                    xb(:,size(xb,2)-N+1:size(xb,2))=endogenous_variables(pp+1-jj:T-hh-jj,:)-endogenous_variables(pp-jj:T-hh-1-jj,:);
                end
            end
            if ps == 1
                if ii == 1
                    x_other_lags = [x_other_lags endogenous_variables(pp+1-jj:T-hh-jj,ii+1:N)];
                else
                    x_other_lags = [x_other_lags endogenous_variables(pp+1-jj:T-hh-jj,1:ii-1) endogenous_variables(pp+1-jj:T-hh-jj,ii+1:N)];
                end
            end
            if ~isequal(controls,0)
                xb=[xb,controls(pp+1-jj:T-hh-jj,:)];
                if ld == 1 && ps == 0
                    xb(:,size(xb,2)-size(controls,2)+1:size(xb,2))=controls(pp+1-jj:T-hh-jj,:)-controls(pp-jj:T-hh-1-jj,:);
                end
            end
            if ~isequal(block_exogenous_controls,0)
                xb=[xb,block_exogenous_controls(pp+1-jj:T-hh-jj,:)];
                if ld == 1 && ps == 0
                    xb(:,size(xb,2)-size(block_exogenous_controls,2)+1:size(xb,2))=block_exogenous_controls(pp+1-jj:T-hh-jj,:)-block_exogenous_controls(pp-jj:T-hh-1-jj,:);
                end
            end
            if leads==1
                xb=[xb,shock_series(pp+1-jj:T-hh-jj,:)];
            end
            jj=jj+1;
        end

        if ps == 1
            xb=[xb,x_other_lags];
        end

        n_x_precomp(hh+1,ii) = size(xb,2);
        x_raw_base{hh+1,ii}  = xb;
        fus_hi = zeros(size(xb,2),1);
        if isfinite(lambda_regime_diff)
            jfus = (k+2):size(xb,2); %every non-shock regressor except the intercept (column k+1)
            fus_hi(jfus) = var(xb(:,jfus),0,1)' ./ (lambda_regime_diff^2*sige2(ii)); %1/D_j
            if regime_diff_intercept
                fus_hi(k+1) = 1/(lambda_regime_diff^2*sige2(ii)); %intercept difference ~ N(0, lambda_regime_diff^2*sige2)
            end
        end
        fus_base{hh+1,ii} = fus_hi;
        if estimate_threshold && collapsed && ismember(hh, threshold_loglik_horizons)
            %per-observation outer products xb_t*xb_t', one row per t, so
            %xb'*diag(w)*xb for every grid candidate's weights w is a single
            %matrix product (see collapsed_loglik_grid at the end of this file);
            %only needed for the horizons whose regressions enter the threshold
            %step (threshold_loglik_horizons: h=0 only in the paper), which
            %saves memory by a factor of up to h_max+1
            U_xb{hh+1,ii} = reshape(xb .* permute(xb,[1 3 2]), size(xb,1), []);
        end

        xt=[];
        if leads==1
            jj=1;
            while jj <= min(p_max,hh)
                xt=[xt,shock_series(pp+1+jj:T-hh+jj,:)];
                jj=jj+1;
            end
        end
        if has_dummies(ii)
            xt=[xt,dummies_all(pp+1+hh:T,dummy_eq(ii,:))];
        end
        x_tail_regime{hh+1,ii} = xt;

        n_x_hi = n_x_precomp(hh+1,ii);

        if ~estimate_threshold
            F0 = exp(-logistic_gamma*(regime_indicator(pp+1:T-hh)-threshold_level));
            F0 = F0./(1+F0);
            F1 = 1-F0;
            F0_base{hh+1,ii} = F0;
            F1_base{hh+1,ii} = F1;
            x_base{hh+1,ii}  = [F0.*xb, F1.*xb];
        end

        if ac == 1
            if hh>0
                acj0 = 0;
                if hh>control_truncation
                    acj0 = hh-control_truncation;
                end
                ac_width = hh - acj0;
            else
                ac_width = 0;
            end
        else
            ac_width = 0;
        end

        bb   = 2*n_x_hi; % full doubled width, before AC/leads/dummies -- matches `b=size(x,2)` in the original, computed right after x=[F_0.*x,F_1.*x]
        n_bh = bb + ac_width + size(xt,2);

        b0_m_bh = zeros(n_bh,1);
        b0_v_bh = 10000000000*eye(n_bh);

        if minnesota_lr==1
            b0_v_bh(1:k,1:k) = (sige2(ii)*(lambda_irf/(1+hh))^2)*eye(k);
            b0_v_bh(n_x_hi+1:n_x_hi+k,n_x_hi+1:n_x_hi+k) = (sige2(ii)*(lambda_irf/(1+hh))^2)*eye(k);
        end


        if minnesota_lags==1
            acj=1;
            while acj<=p_max
                ack=1;
                while ack<=N
                    b0_v_bh(k+1+trend+(acj-1)*N+ack,k+1+trend+(acj-1)*N+ack)=(sige2(ii)/sige2(ack))*(lambda_lags/acj)^2;
                    b0_v_bh(n_x_hi+k+1+trend+(acj-1)*N+ack,n_x_hi+k+1+trend+(acj-1)*N+ack)=(sige2(ii)/sige2(ack))*(lambda_lags/acj)^2;
                    if acj==1 && ack==ii
                        b0_m_bh(k+1+trend+(acj-1)*N+ack)=1;
                        b0_m_bh(n_x_hi+k+1+trend+(acj-1)*N+ack)=1;
                    end
                    ack=ack+1;
                end
                acj=acj+1;
            end
        end

        if ac == 1
            if minnesota_controls == 1
                if hh>0
                    [m_ac, sd_ac] = scc_prior_fcn(hh, control_truncation, mean_decay, lambda_controls, scc_offset);
                    for acj = 1:numel(m_ac)
                        b0_m_bh(bb+acj) = m_ac(acj);
                        b0_v_bh(bb+acj,bb+acj) = sd_ac(acj)^2;
                    end
                end
            end
        end

        if impact_prior==1
            if hh==0
                if ii==1 && proxy_first==1
                    b0_m_bh(1:k)=norm_sign;
                    b0_m_bh(n_x_hi+1:n_x_hi+k)=norm_sign;
                    b0_v_bh(1:k,1:k)=sige2(ii)*(lambda_impact^2)*eye(k);
                    b0_v_bh(n_x_hi+1:n_x_hi+k,n_x_hi+1:n_x_hi+k)=sige2(ii)*(lambda_impact^2)*eye(k);
                else
                    b0_v_bh(1:k,1:k)=sige2(ii)*(lambda_impact_others^2)*eye(k);
                    b0_v_bh(n_x_hi+1:n_x_hi+k,n_x_hi+1:n_x_hi+k)=sige2(ii)*(lambda_impact_others^2)*eye(k);
                end
            end
        end

        b0_v_base{hh+1,ii} = b0_v_bh;
        b0_m_base{hh+1,ii} = b0_m_bh;

    end
end

%% Main sampling loop
threshold_vec = threshold_level; %threshold draws start at threshold_level (MATLAB Coder: set on every path; unused when the threshold is fixed)
threshold_vec_star = threshold_level; threshold_level_star = threshold_level; logistic_gamma_star = logistic_gamma; infeasible = 0; %MATLAB Coder: defined on every path
x_star = []; xb = []; F0_grid = []; F1_grid = []; coder.varsize('F0_grid','F1_grid',[Inf Inf]);
y_star = zeros(0,1); y_shock0 = zeros(0,1); y_shock1 = zeros(0,1); errors_star = zeros(0,1); coder.varsize('y_star','y_shock0','y_shock1','errors_star',[Inf 1],[1 0]);
loglik_grid = zeros(griddy_ngrid,1); logliks = zeros(1, N*(h_max+1)); logliks_star = zeros(1, N*(h_max+1));
irfdiffg = []; errors_g = []; coder.varsize('irfdiffg','errors_g',[Inf Inf]);

g=1;
while g <= CAPN

    if show_progress && mod(g,print_every)==0
      if ~coder.target('MATLAB') %MATLAB Coder only (web tool progress bar); MATLAB runs the else branch below unchanged
        coder.ceval('blp_progress', int32(g), int32(CAPN));
      else
        %Show progress on screen even while BLP_replication_run.m has a
        %diary log open (diary mirrors everything sent to the screen to
        %that file for as long as it's on), without it ending up in
        %replication_results.txt: toggle diary off just for this fprintf,
        %then straight back on again right after (bare "diary on" resumes
        %the same log file MATLAB already has open, no path needed here).
        diary_was_on = strcmp(get(0,'Diary'),'on');
        if diary_was_on
            diary off
        end
        fprintf('draw %d of %d\n', g, CAPN);
        if diary_was_on
            diary on
        end
      end
    end

    irfg  = zeros(1, 2*k*N*(h_max+1));
    if smoothing == 1
        irfdiffg = zeros(1, 2*k*N*(h_max+1));
    end
    corrg  = zeros(1, N*(h_max+1));
    corr5g = zeros(1, N*(h_max+1));
    corr2g = zeros(1, N*(h_max+1));
    corrhg = zeros(1, h_max+1);
    if ac == 1
        errors_g = zeros(errors_rows, N*(h_max+1));
    end

    if estimate_threshold
        threshold_level = threshold_vec;

        if use_grid
            % Accumulated across every (h,i) below, one column per grid
            % candidate; combined with griddy_logprior after the h/i loop
            % to draw the next threshold_vec exactly (see that block).
            loglik_grid = zeros(griddy_ngrid,1);
        else
            logliks      = zeros(1, N*(h_max+1));
            logliks_star = zeros(1, N*(h_max+1));

            logistic_gamma_star = logistic_gamma; % fixed gamma, same for current and proposed
            g_1 = rndc(t_nu)/t_nu;
            threshold_vec_star = threshold_vec + chol((1/g_1)*proposal_scale)'*randn(1,1);
            infeasible = 0;
            if threshold_vec_star<=threshold_lower || threshold_vec_star>=threshold_upper
                threshold_vec_star = threshold_vec;
                infeasible = 1;
            end
            threshold_level_star = threshold_vec_star;
        end
    end

    h=0;
    while h<=h_max
        errors_hg = zeros(T-p_run-h, N); %per-variable residuals at this horizon, for the cross-variable correlation diagnostic below
        i=1;
        while i<=N

            hi_idx = N*h+i;
            n_x = n_x_precomp(h+1,i);

            if ~estimate_threshold
                %% ---- Fixed-regime fast path: x fully precomputed ----
                y = y_base{h+1,i};
                x = x_base{h+1,i};

                if ac == 1
                    if h>0
                        j=0;
                        if h>control_truncation, j=h-control_truncation; end
                        while j<=h-1
                            x=[x,errors_g(p_run+1+j:T-h+j,N*j+i)];
                            j=j+1;
                        end
                    end
                end

                n_xnd = size(x,2); % matches n_xnd=size(x,2) in the original -- width before leads/dummies, used below to size betagl on g>1

                x=[x, x_tail_regime{h+1,i}];

                if smoothing == 1
                    if h>0
                        F0 = F0_base{h+1,i};
                        F1 = F1_base{h+1,i};
                        y = y - F0.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,1:k)';
                        y = y - F1.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                    end
                end

            else
                %% ---- MH/griddy path: reweight the precomputed raw block ----
                xb = x_raw_base{h+1,i};

                F0 = exp(-logistic_gamma*(regime_indicator(p_run+1:T-h)-threshold_level));
                F0 = F0./(1+F0);
                F1 = 1-F0;

                x = [F0.*xb, F1.*xb];

                if ac == 1
                    if h>0
                        j=0;
                        if h>control_truncation, j=h-control_truncation; end
                        while j<=h-1
                            x=[x,errors_g(p_run+1+j:T-h+j,N*j+i)];
                            j=j+1;
                        end
                    end
                end

                n_xnd = size(x,2); % matches n_xnd=size(x,2) in the original

                x = [x, x_tail_regime{h+1,i}];

                y = y_base{h+1,i};
                if smoothing == 1
                    if h>0
                        y = y - F0.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,1:k)';
                        y = y - F1.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                    end
                end

                if use_grid
                    %% ---- griddy/collapsed: regime weights for every grid candidate at once; residuals/logliks computed after betag is drawn below, once per candidate rather than rebuilding a full design matrix per candidate ----
                    F0_grid = exp(-logistic_gamma*(regime_indicator(p_run+1:T-h)-threshold_grid')); % (T-p_run-h) x griddy_ngrid, one column per candidate
                    F0_grid = F0_grid./(1+F0_grid);
                    F1_grid = 1-F0_grid;
                    if smoothing == 1 && h>0
                        y_shock0 = shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,1:k)';
                        y_shock1 = shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                    end
                else
                    %% ---- random-walk MH: also build the single proposed-threshold design ----
                    F0_star = exp(-logistic_gamma_star*(regime_indicator(p_run+1:T-h)-threshold_level_star));
                    F0_star = F0_star./(1+F0_star);
                    F1_star = 1-F0_star;

                    x_star = [F0_star.*xb, F1_star.*xb];

                    if ac == 1
                        if h>0
                            j=0;
                            if h>control_truncation, j=h-control_truncation; end
                            while j<=h-1
                                x_star=[x_star,errors_g(p_run+1+j:T-h+j,N*j+i)];
                                j=j+1;
                            end
                        end
                    end

                    x_star = [x_star, x_tail_regime{h+1,i}];

                    y_star = y_base{h+1,i};
                    if smoothing == 1
                        if h>0
                            y_star = y_star - F0_star.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,1:k)';
                            y_star = y_star - F1_star.*shock_series(p_run+1:T-h,1:k)*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                        end
                    end
                end
            end

            p = p_max; % reset for prior-parameter indexing, matching the original's reset before "PRIOR PARAMETERS"

            %% ---- Prior parameters: precomputed base + runtime smoothing overlay ----
            b0_m = b0_m_base{h+1,i};
            b0_v = b0_v_base{h+1,i};

            if smoothing == 1
                if h<peak && h>0
                    b0_v(1:k,1:k) = (sige2(i)*(lambda_smooth/(base+peak-h))^2)*eye(k);
                    b0_v(n_x+1:n_x+k,n_x+1:n_x+k) = (sige2(i)*(lambda_smooth/(base+peak-h))^2)*eye(k);
                    b0_m(1:k) = (1-gamma_lr^(peak-h))*prmtr_level_store(N*(h-1)+i,1:k)';
                    b0_m(n_x+1:n_x+k) = (1-gamma_lr^(peak-h))*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                end
                if h>=peak && h>0
                    b0_v(1:k,1:k) = (sige2(i)*(lambda_smooth/(base+h-peak))^2)*eye(k);
                    b0_v(n_x+1:n_x+k,n_x+1:n_x+k) = (sige2(i)*(lambda_smooth/(base+h-peak))^2)*eye(k);
                    b0_m(1:k) = (gamma_lr^(h-peak)-1)*prmtr_level_store(N*(h-1)+i,1:k)';
                    b0_m(n_x+1:n_x+k) = (gamma_lr^(h-peak)-1)*prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)';
                end
            end

            v0 = 0; d0 = 0;
            if minnesota_variance == 1
                v0 = lambda_var;
                if horizon_expand == 1
                    d0 = (v0+2)*sige2(i)*(h+1);
                else
                    d0 = (v0+2)*sige2(i);
                end
            end

            if g==1
                betagl = prmtr_point_store((i-1)*(h_max+1)+h+1,:)';
                if ac == 1
                    if h>0
                        betagl=[betagl;zeros(min(h,control_truncation),1)];
                    end
                end
                if leads==1 && h>0
                    betagl=[betagl;zeros(k*min(h,p),1)];
                end
                if has_dummies(i)
                    betagl=[betagl;zeros(nnz(dummy_eq(i,:)),1)];
                end
            else
                betagl = prmtr_lag_store(N*h+i,1:n_xnd)';
                if leads==1 && h>0
                    betagl=[betagl;leads_lag_store(N*h*k+i,1:k*min(p,h))'];
                end
                if has_dummies(i)
                    betagl=[betagl;reshape(dummies_lag_store(h+1,dummy_eq(i,:),i),[],1)];
                end
            end

            if isempty(sign_restrictions), sr_i = []; else, sr_i = sign_restrictions(i); end %[] keeps GEN_BETA's legacy hard-coded NZ restrictions
            %=================START SAMPLING================
            if collapsed && g>1
                %collapsed threshold step: coefficients first, given the new
                %threshold and the residual variance the threshold step used,
                %then the residual variance given them (see header note)
                betag = GEN_BETA(y,x,sig2_store(hi_idx),b0_m,b0_v,i,h,k,n_x,norm_sign,sign_lag,prior_only,fus_base{h+1,i},sr_i);
                sig2g = GEN_SIG(y,x,betag,v0,d0,prior_only);
            else
                sig2g = GEN_SIG(y,x,betagl,v0,d0,prior_only);
                betag = GEN_BETA(y,x,sig2g,b0_m,b0_v,i,h,k,n_x,norm_sign,sign_lag,prior_only,fus_base{h+1,i},sr_i);
            end
            if collapsed
                sig2_store(hi_idx) = sig2g;
            end
            %===============================================

            errors = y-x*betag;
            if estimate_threshold
                if strcmp(threshold_sampler,'griddy')
                    %% ---- griddy: residual sum of squares for every grid candidate at once, reusing this sweep's betag/sig2g (same conditioning as the random-walk MH path's errors_star) ----
                    xb_beta0 = xb*betag(1:n_x);
                    xb_beta1 = xb*betag(n_x+1:2*n_x);
                    if size(x,2) > 2*n_x
                        fitted_rest = x(:,2*n_x+1:end)*betag(2*n_x+1:end); % ac/leads/dummies columns -- threshold-invariant, same for every grid candidate
                    else
                        fitted_rest = 0;
                    end
                    fitted_grid = F0_grid.*xb_beta0 + F1_grid.*xb_beta1 + fitted_rest; % (T-p_run-h) x griddy_ngrid
                    if smoothing == 1 && h>0
                        y_grid = y_base{h+1,i} - F0_grid.*y_shock0 - F1_grid.*y_shock1;
                    else
                        y_grid = y_base{h+1,i};
                    end
                    errors_grid = y_grid - fitted_grid; % broadcasts to (T-p_run-h) x griddy_ngrid
                    rss_grid = sum(errors_grid.^2, 1); % 1 x griddy_ngrid
                    if ismember(h, threshold_loglik_horizons)
                        loglik_grid = loglik_grid + (-log(sqrt(2*pi*sig2g))-0.5*rss_grid/sig2g)'; % griddy_ngrid x 1, accumulated across every (h,i)
                    end
                elseif collapsed
                    %% ---- collapsed: this regression's log marginal likelihood for every grid candidate, coefficients integrated out ----
                    if ~ismember(h, threshold_loglik_horizons)
                        % this horizon does not enter the threshold step
                    elseif smoothing == 1 && h>0
                        loglik_grid = loglik_grid + collapsed_loglik_grid(xb, x(:,2*n_x+1:end), U_xb{h+1,i}, F0_grid, y_base{h+1,i}, y_shock0, y_shock1, b0_m, b0_v, n_x, sig2g, fus_base{h+1,i});
                    else
                        loglik_grid = loglik_grid + collapsed_loglik_grid(xb, x(:,2*n_x+1:end), U_xb{h+1,i}, F0_grid, y_base{h+1,i}, [], [], b0_m, b0_v, n_x, sig2g, fus_base{h+1,i});
                    end
                else
                    errors_star = y_star-x_star*betag;
                end
            end

            corr_pair = serial_correlation_pair_fcn(errors,sc_orders,0);
            corrg(hi_idx)  = corr_pair(1);
            corr2g(hi_idx) = corr_pair(2);
            corr5g(hi_idx) = corr_pair(3);
            errors_hg(:,i) = errors;

            if ac == 1
                errors_g(:,N*h+i) = [zeros(p+h+scc_shift,1);errors]; % errors = y-x*betag, already computed above -- avoid recomputing it
            end

            if has_dummies(i)
                dummies_lag_store(h+1,dummy_eq(i,:),i)=betag(length(betag)-nnz(dummy_eq(i,:))+1:length(betag))';
                betag=betag(1:length(betag)-nnz(dummy_eq(i,:)));
            end
            if leads==1 && h>0
                leads_lag_store(N*h*k+i,1:k*min(p,h))=betag(length(betag)-k*min(p,h)+1:length(betag))';
                betag=betag(1:length(betag)-k*min(p,h));
            end

            prmtr_lag_store(N*h+i,1:length(betag))=betag';

            if smoothing == 1
                irfdiffg((hi_idx-1)*2*k+1:hi_idx*2*k) = [betag(1:k);betag(n_x+1:n_x+k)]';
                if h>0
                    betag(1:k)=prmtr_level_store(N*(h-1)+i,1:k)'+betag(1:k);
                    betag(n_x+1:n_x+k)=prmtr_level_store(N*(h-1)+i,n_x+1:n_x+k)'+betag(n_x+1:n_x+k);
                end
                prmtr_level_store(N*h+i,1:length(betag))=betag';
            end

            irfg((hi_idx-1)*2*k+1:hi_idx*2*k) = [betag(1:k);betag(n_x+1:n_x+k)]';

            if estimate_threshold && ~use_grid
                logliks(hi_idx)      = -log(sqrt(2*pi*sig2g))-0.5*(errors'*errors)/sig2g;
                logliks_star(hi_idx) = -log(sqrt(2*pi*sig2g))-0.5*(errors_star'*errors_star)/sig2g;
            end

            i=i+1;
        end
        corr_i_out = (sum(sum(abs(corrcoef(errors_hg))))-N)/(N^2-N+eps); %average absolute cross-variable correlation of errors at this horizon, same formula as BLP_gibbs_linear_core.m
        corrhg(h+1) = corr_i_out;
        h=h+1;
    end

    if estimate_threshold
        if use_grid
            %% ---- griddy/collapsed: exact (up to the fixed grid's discretization) draw from the threshold's (full or collapsed) conditional, no accept/reject ----
            if prior_only
                loglik_grid_total = griddy_logprior; %prior_only: the threshold is drawn from its prior alone, ignoring the data (like GEN_BETA/GEN_SIG); the regime weights still use the observed transition variable
            else
                loglik_grid_total = threshold_loglik_weight*loglik_grid + griddy_logprior; % griddy_ngrid x 1
            end
            if weight_grid_by_width && ~prior_on_percentile
                loglik_grid_total = loglik_grid_total + log(threshold_grid_width); %probability mass = density x width of the interval each candidate stands for
            end
            w = exp(loglik_grid_total - max(loglik_grid_total)); % log-sum-exp normalization for numerical stability
            w = w/sum(w);
            sel = find(rand<=cumsum(w),1,'first');
            if isempty(sel) % guards against cumsum(w)'s last entry landing just under 1 by floating-point round-off
                sel = griddy_ngrid;
            end
            threshold_vec = threshold_grid(sel(1));
            if g>N0
                threshold_grid_prob_sum = threshold_grid_prob_sum + w;
            end
        else
            if prior_on_percentile %prior density over the value: Beta density at the interpolated percentile times dp/dtau
                [threshold_prctile, dpdz]           = prctile_interp_fcn(regime_indicator, threshold_vec);
                [threshold_prctile_star, dpdz_star] = prctile_interp_fcn(regime_indicator, threshold_vec_star);
                logprior      = log(dist_beta(threshold_prctile,a0_beta,b0_beta)) + log(dpdz);
                logprior_star = log(dist_beta(threshold_prctile_star,a0_beta,b0_beta)) + log(dpdz_star);
            else
                threshold_prctile      = sum(regime_indicator<threshold_vec)/length(regime_indicator);
                threshold_prctile_star = sum(regime_indicator<threshold_vec_star)/length(regime_indicator);
                logprior      = log(dist_beta(threshold_prctile,a0_beta,b0_beta));
                logprior_star = log(dist_beta(threshold_prctile_star,a0_beta,b0_beta));
            end
            hmask = ismember(floor((0:numel(logliks)-1)/N), threshold_loglik_horizons); % which (h,i) regressions enter the threshold step
            if prior_only %the threshold is drawn from its prior alone, ignoring the data
                loglik      = logprior;
                loglik_star = logprior_star;
            else
                loglik      = threshold_loglik_weight*sum(logliks(hmask))     + logprior;
                loglik_star = threshold_loglik_weight*sum(logliks_star(hmask))+ logprior_star;
            end

            alpha_star = exp(loglik_star - loglik);
            u_1 = rand;
            if u_1<alpha_star && infeasible==0
                accept = accept+1;
                threshold_vec = threshold_vec_star;
            end
        end
        thresholdmm_all(g) = threshold_vec;
    end

    if g>N0
        row = g - N0;
        irfmm(row,:) = irfg;
        if smoothing == 1
            irfdiffmm(row,:) = irfdiffg;
        end
        corrmm(row,:)  = corrg;
        corr5mm(row,:) = corr5g;
        corr2mm(row,:) = corr2g;
        corrhmm(row,:) = corrhg;
        if estimate_threshold
            thresholdmm(row) = threshold_vec;
        end
    end

    g=g+1;
end

%% Posterior moments (equal-tailed bands, same as original scripts)
posterior_moments = moments_fcn(irfmm,c_level);

Bayes_irfs=[]; Bayes_irfs_median=[]; Bayes_irfs_lower=[]; Bayes_irfs_upper=[];
for h=0:h_max
    Bayes_irfs        = [Bayes_irfs,        posterior_moments(2*k*N*h+1:2*k*N*h+2*k*N,1)];
    Bayes_irfs_median = [Bayes_irfs_median, posterior_moments(2*k*N*h+1:2*k*N*h+2*k*N,3)];
    Bayes_irfs_lower  = [Bayes_irfs_lower,  posterior_moments(2*k*N*h+1:2*k*N*h+2*k*N,4)];
    Bayes_irfs_upper  = [Bayes_irfs_upper,  posterior_moments(2*k*N*h+1:2*k*N*h+2*k*N,5)];
end

out.irfmm     = irfmm;
out.irfdiffmm = irfdiffmm;
out.sc_orders = sc_orders;
out.corrmm    = corrmm;
out.corr5mm   = corr5mm;
out.corr2mm   = corr2mm;
out.corrhmm   = corrhmm;
out.thresholdmm     = thresholdmm;
out.thresholdmm_all = thresholdmm_all;
out.accept           = accept;
if use_grid
    out.threshold_grid       = threshold_grid;
    out.threshold_grid_prob  = threshold_grid_prob_sum/MM;
    out.threshold_grid_width = threshold_grid_width;
    out.threshold_grid_p     = threshold_grid_p;
else
    out.threshold_grid       = zeros(0,1); %MATLAB Coder: same field order and type as above
    out.threshold_grid_prob  = zeros(0,1);
    out.threshold_grid_width = zeros(0,1);
    out.threshold_grid_p     = zeros(0,1);
end
out.Bayes_irfs        = Bayes_irfs';
out.Bayes_irfs_median = Bayes_irfs_median';
out.Bayes_irfs_lower  = Bayes_irfs_lower';
out.Bayes_irfs_upper  = Bayes_irfs_upper';

end


function ll = collapsed_loglik_grid(xb, Z, U_xb, F0g, y0, d0, d1, b0_m, b0_v, n_x, s2, fus)
%COLLAPSED_LOGLIK_GRID  Log marginal likelihood (coefficients integrated
%   out) of one (h,i) regression, for every threshold grid candidate, up to
%   an additive constant that is the same for every candidate.
%
%   Model for candidate tau: y(tau) = [F0.*xb, F1.*xb, Z]*beta + e,
%   e ~ N(0, s2*I), beta ~ N(b0_m, b0_v) with b0_v diagonal, F1 = 1-F0.
%   Reparameterized as (beta1, gamma, beta_d = beta0-beta1), so that
%   x*beta = W*[beta1; gamma] + V(tau)*beta_d with W = [xb, Z] fixed and
%   V(tau) = F0(tau).*xb. The prior precision in the new coordinates is
%   T'*inv(b0_v)*T (T the linear map back to the old ones), which keeps the
%   W block diagonal; the marginal likelihood is invariant to the change of
%   coordinates. The posterior precision A(tau) is then factored blockwise:
%   chol of the fixed W block once, and only the n_x-by-n_x Schur
%   complement per candidate.
%
%   Inputs: xb (n x n_x) unweighted regressors; Z (n x nz) threshold-
%   invariant extra columns (AC controls, leads, dummies); U_xb per-obs
%   outer products of xb (n x n_x^2); F0g (n x G) regime-0 weights for each
%   candidate; y0 (n x 1) LHS before any smoothing adjustment; d0, d1
%   (n x 1, or [] for no adjustment) so that y(tau) = y0 - F0.*d0 - F1.*d1;
%   b0_m, b0_v prior; n_x; s2 residual variance; fus (n_x x 1) extra prior
%   precision on each regime difference beta0_j-beta1_j (see GEN_BETA) --
%   in the reparameterized coordinates that is simply extra precision on
%   beta_d, so it only adds to the beta_d diagonal of A and to r_V.
%   Output: ll (G x 1).

[n, G] = size(F0g);
nz  = size(Z,2);
nw  = n_x + nz;
lam = 1./diag(b0_v);
lm  = lam.*b0_m;
lam0 = lam(1:n_x);
lam1 = lam(n_x+1:2*n_x);
lamz = lam(2*n_x+1:end);

W    = [xb, Z];
A_WW = (W'*W)/s2 + diag([lam0+lam1; lamz]);
L    = chol(A_WW); % upper triangular, L'*L = A_WW; its log-determinant is the same for every candidate, so it's left out of ll

if isempty(d0)
    Yg = repmat(y0,1,G);
else
    Yg = y0 - F0g.*d0 - (1-F0g).*d1; % n x G
end
r_W = W'*Yg/s2 + [lm(1:n_x)+lm(n_x+1:2*n_x); lm(2*n_x+1:end)]; % nw x G
r_V = xb'*(F0g.*Yg)/s2 + lm(1:n_x) + fus.*(b0_m(1:n_x)-b0_m(n_x+1:2*n_x)); % n_x x G
yy  = sum(Yg.^2,1)/s2;                                         % 1 x G
zW  = L'\r_W;                                                  % nw x G

D0 = diag(lam0);
DV = diag(lam0 + fus); % beta_d's own prior precision: the diagonal prior's plus the regime-difference prior's
A_WV = permute(reshape(F0g'*U_xb, G, n_x, n_x), [2 3 1]);       % xb'*diag(F0)*xb, n_x x n_x x G
A_VV = permute(reshape((F0g.^2)'*U_xb, G, n_x, n_x), [2 3 1]);  % xb'*diag(F0.^2)*xb
if nz>0
    UZ   = reshape(Z .* permute(xb,[1 3 2]), n, nz*n_x);        % per-obs Z_t*xb_t'
    A_WV = cat(1, A_WV, permute(reshape(F0g'*UZ, G, nz, n_x), [2 3 1])); % [xb; Z]'*diag(F0)*xb, nw x n_x x G
end
A_WV = A_WV/s2;
A_WV(1:n_x,:,:) = bsxfun(@plus, A_WV(1:n_x,:,:), D0);  % prior cross-precision between beta1 and beta_d (bsxfun rather than implicit expansion so this also runs in Octave)
A_VV = bsxfun(@plus, A_VV/s2, DV);
C    = reshape(L'\reshape(A_WV, nw, n_x*G), nw, n_x, G);       % L'\A_WV for every candidate in one solve

ll = -Inf(G,1);
for j = 1:G
    Cj = C(:,:,j);
    S  = A_VV(:,:,j) - Cj'*Cj;
    S  = (S+S')/2;
    [Rs, flag] = chol(S);
    if flag>0
        continue % numerically singular for this candidate -- give it zero weight
    end
    zV = Rs'\(r_V(:,j) - Cj'*zW(:,j));
    ll(j) = -sum(log(diag(Rs))) - 0.5*yy(j) + 0.5*(zW(:,j)'*zW(:,j) + zV'*zV);
end
end
