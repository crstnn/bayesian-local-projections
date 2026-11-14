function [R, S] = blp_webtool_entry(endog, shock, bx, sign_restr, settings) %#codegen
%BLP_WEBTOOL_ENTRY  MATLAB Coder entry point for the BLP web tool.
%
%   [R, S] = BLP_WEBTOOL_ENTRY(endog, shock, bx, sign_restr, settings)
%
%   Reproduces BLP_Gibbs_linear_NZ_run.m (setup, classical LP, BLP core and
%   post-processing) for the options exposed in the web tool, so that the
%   professor's code in ../linear-blp-matlab-code stays the single source of
%   truth for the econometrics. Fixed settings are hard-coded here exactly as
%   in the run script; MATLAB Coder folds them as constants.
%
%   Inputs
%     endog      T x N   response variables (N <= 5); column 1 is the proxied
%                        variable when proxy_first = 1
%     shock      T x 1   shock / proxy series
%     bx         T x nbx block exogenous controls (0 <= nbx <= 5)
%     sign_restr N x 1   impact sign restriction per response (+1, -1, 0)
%     settings   1 x 17  see the SETTINGS table below
%
%   Outputs
%     R  (h_max+1) x (7*l*N + 12*N) result blocks, see RESULT LAYOUT below
%     S  1 x 7  [avg_corrh avg_corr1 avg_corr2 l k N h_max]
%
%   SETTINGS (index: name)
%     1 p | 2 h_max | 3 monthly | 4 proxy_first | 5 trend | 6 ps_ld
%     7 leads | 8 sign_asymmetry | 9 normalize | 10 iv | 11 smoothing
%     12 impact_prior | 13 prior_only | 14 seed | 15 N0 | 16 MM
%     17 progress_every
%
%   RESULT LAYOUT (column blocks of R, in order; w = l*N)
%     LP point, LP lower, LP upper                       3 blocks of width w
%     BLP mean, BLP median, BLP lower, BLP upper         4 blocks of width w
%     SC1 mean/lower/upper, SC2 ..., SC5 ...             9 blocks of width N
%     Compare (positive vs negative shock) mean/lo/up    3 blocks of width N
%                                                      (zeros unless l = 2)

coder.varsize('shock_series', [Inf 2], [1 1]);
coder.varsize('norm_sign', [2 1], [1 0]);

%% Settings
p              = settings(1);
h_max          = settings(2);
monthly        = settings(3) ~= 0;
proxy_first    = settings(4);
trend          = settings(5);
ps_ld          = settings(6);
leads          = settings(7);
sign_asymmetry = settings(8) ~= 0;
normalize      = settings(9);
iv             = settings(10);
smoothing      = settings(11);
impact_prior   = settings(12);
prior_only     = settings(13) ~= 0;
seed           = settings(14);
N0             = settings(15);
MM             = settings(16);
progress_every = settings(17);

rng(seed); % run script: rng(seed) before any estimation

N = size(endog, 2);

%% Shock series and sign asymmetry (run script lines 67-78)
norm_sign = 1;
shock_series = shock;
if sign_asymmetry
    norm_sign = [1; -1];
    shock_series_positive = shock .* (shock > 0);
    shock_series_negative = shock .* (shock < 0);
    shock_series = [norm_sign(1)*shock_series_positive, norm_sign(2)*shock_series_negative];
end
k = size(shock_series, 2);

if iv
    if sign_asymmetry
        l = 2;
    else
        l = 1;
    end
else
    l = k;
end

%% Data inputs not exposed in the web tool (run script lines 52-65)
T = size(endog, 1);
controls = 0;
dummies1 = zeros(T, 1);
dummies2 = zeros(T, 1);

% The code tests for block exogenous controls with `if bx ~= 0`, which is
% true only when EVERY element is nonzero. Shift any column containing an
% exact zero by a constant: the regressions include an intercept (and long
% differences cancel constants), so the estimates are unchanged.
block_exogenous_controls = bx;
for j = 1:size(block_exogenous_controls, 2)
    if any(block_exogenous_controls(:, j) == 0)
        block_exogenous_controls(:, j) = block_exogenous_controls(:, j) ...
            + 2*max(abs(block_exogenous_controls(:, j))) + 1;
    end
end

%% Global settings (run script lines 104-137)
c_level = 0.68;
if prior_only
    c_level = 0.99;
end
ld = ps_ld;
ps = ps_ld;
neweywest = 1;
ac = 1;
control_truncation = 1;

%% Priors (run script lines 140-186)
minnesota_lr = 0;          lambda_irf = 30;
lambda_smooth = 8;
if monthly
    gamma_lr = 0.999;  peak = 18;  base = 20;
else
    gamma_lr = 0.99;   peak = 6;   base = 12;
end
minnesota_lags = 0;        lambda_lags = 1;
minnesota_variance = 1;    lambda_var = 50;   horizon_expand = 0;
minnesota_controls = 1;    lambda_controls = 1/3;   mean_decay = 0.75;
prior_iv = impact_prior;   iv_prior_mean = 1; iv_prior_var = 0.5^2;
lambda_impact = 0.5;       lambda_impact_others = 15;

if any(sign_restr ~= 0)
    sign_lag = 0;          % impact-only restrictions in the web tool
else
    sign_lag = -1;
end

n_x = 0;
orthogonalize = 1;

%% Classical LP (run script lines 195-216)
[irfs, ses, ~, ~] = CLP_fcn(endog, controls, block_exogenous_controls, shock_series, l, ...
    orthogonalize, dummies1, dummies2, norm_sign, iv, h_max, p, neweywest, ld, leads, ps, trend);

if normalize == 1
    normalize_factor = zeros(l, 1);
    for i = 1:l
        normalize_factor(i) = irfs(1, i);
    end
    for j = 1:N
        for i = 1:l
            irfs(:, (j-1)*l+i) = norm_sign(i)*irfs(:, (j-1)*l+i) ./ normalize_factor(i);
            ses(:, (j-1)*l+i) = ses(:, (j-1)*l+i) ./ abs(normalize_factor(i));
            ses(1, i) = 0;
        end
    end
end

zq = norminv(1 - (1 - c_level)/2);
irfs_lower = irfs - zq*ses;
irfs_upper = irfs + zq*ses;

%% Bayesian LP (run script lines 223-288)
opts = struct();
opts.norm_sign = norm_sign;
opts.n_x = n_x;
opts.l = l;
opts.controls = controls;
opts.block_exogenous_controls = block_exogenous_controls;
opts.dummies1 = dummies1;
opts.dummies2 = dummies2;
opts.p = p;
opts.h_max = h_max;
opts.iv = iv;
opts.orthogonalize = orthogonalize;
opts.c_level = c_level;
opts.ld = ld;
opts.ps = ps;
opts.trend = trend;
opts.neweywest = neweywest;
opts.ac = ac;
opts.scc_origin = 'same';
opts.control_truncation = control_truncation;
opts.leads = leads;
opts.minnesota_lr = minnesota_lr;
opts.lambda_irf = lambda_irf;
opts.smoothing = smoothing;
opts.lambda_smooth = lambda_smooth;
opts.gamma_lr = gamma_lr;
opts.peak = peak;
opts.base = base;
opts.minnesota_lags = minnesota_lags;
opts.lambda_lags = lambda_lags;
opts.minnesota_variance = minnesota_variance;
opts.lambda_var = lambda_var;
opts.horizon_expand = horizon_expand;
opts.minnesota_controls = minnesota_controls;
opts.lambda_controls = lambda_controls;
opts.mean_decay = mean_decay;
opts.prior_iv = prior_iv;
opts.iv_prior_mean = iv_prior_mean;
opts.iv_prior_var = iv_prior_var;
opts.proxy_first = proxy_first;
opts.impact_prior = impact_prior;
opts.lambda_impact = lambda_impact;
opts.lambda_impact_others = lambda_impact_others;
opts.sign_lag = sign_lag;
opts.sign_restrictions = sign_restr;
opts.prior_only = prior_only;
opts.N0 = N0;
opts.MM = MM;
opts.verbose = false;
opts.show_progress = true;
opts.print_every = progress_every;

result = BLP_gibbs_linear_core(endog, shock_series, opts);
irfmm = result.irfmm;

%% Normalization of BLP draws (run script lines 298-318)
if normalize == 1
    normalize_factor_b = zeros(1, l);
    for i = 1:l
        normalize_factor_b(i) = mean(irfmm(:, i));
    end
    for h = 0:h_max
        for j = 1:N
            for i = 1:l
                irfmm(:, h*N*l+(j-1)*l+i) = norm_sign(i)*irfmm(:, h*N*l+(j-1)*l+i) ./ normalize_factor_b(i);
            end
        end
    end
    for i = 1:l
        irfmm(:, i) = norm_sign(i) .* ones(size(irfmm, 1), 1);
    end
end

%% Posterior moments (run script lines 320-346); moments are per column, so
%% only the IRF columns are needed
w = l*N;
H = h_max + 1;
pm = moments_fcn(irfmm, c_level);
B_mean = zeros(H, w); B_med = zeros(H, w); B_lo = zeros(H, w); B_hi = zeros(H, w);
for h = 0:h_max
    rows = l*N*h + (1:w);
    B_mean(h+1, :) = pm(rows, 1)';
    B_med(h+1, :)  = pm(rows, 3)';
    B_lo(h+1, :)   = pm(rows, 4)';
    B_hi(h+1, :)   = pm(rows, 5)';
end

%% Serial correlation diagnostics (run script lines 348-352, 547-601)
[sc1_pe, sc1_lo, sc1_hi] = sc_moments(result.corrmm, N, h_max);
[sc2_pe, sc2_lo, sc2_hi] = sc_moments(result.corr2mm, N, h_max);
[sc5_pe, sc5_lo, sc5_hi] = sc_moments(result.corr5mm, N, h_max);
avg_corrhmm = mean(mean(result.corrhmm));
avg_corrmm  = mean(mean(result.corrmm));
avg_corr2mm = mean(mean(result.corr2mm(:, 2*N+1:end)));

%% Positive vs negative shock comparison (run script lines 690-720)
C_mean = zeros(H, N); C_lo = zeros(H, N); C_hi = zeros(H, N);
if l == 2
    irfmm_compare = zeros(size(irfmm, 1), N*H);
    col = 0;
    for h = 0:h_max
        for j = 1:N
            col = col + 1;
            irfmm_compare(:, col) = norm_sign(1)*irfmm(:, h*N*l+(j-1)*l+1) ...
                - norm_sign(2)*irfmm(:, h*N*l+(j-1)*l+2);
        end
    end
    pmc = moments_fcn(irfmm_compare, c_level);
    for h = 0:h_max
        rows = N*h + (1:N);
        C_mean(h+1, :) = pmc(rows, 1)';
        C_lo(h+1, :)   = pmc(rows, 4)';
        C_hi(h+1, :)   = pmc(rows, 5)';
    end
end

R = [irfs, irfs_lower, irfs_upper, B_mean, B_med, B_lo, B_hi, ...
     sc1_pe, sc1_lo, sc1_hi, sc2_pe, sc2_lo, sc2_hi, sc5_pe, sc5_lo, sc5_hi, ...
     C_mean, C_lo, C_hi];
S = [avg_corrhmm, avg_corrmm, avg_corr2mm, l, k, N, h_max];
end

function [pe, lo, hi] = sc_moments(corr_draws, N, h_max)
%SC_MOMENTS  95% posterior moments of residual serial correlation, reshaped
%   to (h_max+1) x N as in the run script.
pms = moments_fcn(corr_draws, 0.95);
pe = zeros(h_max+1, N); lo = zeros(h_max+1, N); hi = zeros(h_max+1, N);
for h = 0:h_max
    rows = N*h + (1:N);
    pe(h+1, :) = pms(rows, 1)';
    lo(h+1, :) = pms(rows, 4)';
    hi(h+1, :) = pms(rows, 5)';
end
end
