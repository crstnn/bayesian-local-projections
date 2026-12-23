function cases = fixture_cases()
%FIXTURE_CASES  Option combinations covered by the MATLAB-vs-backend tests.
%
%   Each case has: name, data ('nz' or 'synthetic_monthly'), settings (see
%   blp_webtool_entry), sign_restr, n_resp (number of NZ responses used),
%   use_bx, bx_zeros, restricted (true when sign restrictions make the
%   chain path-dependent, so only statistical closeness is expected),
%   outliers (dates with an impulse dummy) and outlier_eq (responses x
%   dates, 1 where a dummy enters that response's equation).

% settings: p h_max monthly proxy_first trend ps_ld leads sign_asym normalize
%           iv smoothing impact_prior prior_only seed N0 MM progress_every peak
%           scc_lags lambda_smooth
% 25 burn-in and 475 retained draws, as in the run scripts and the web tool.
base = [4 20 0 1 1 0 1 0 0 0 1 1 0 9999 25 475 50 -1 1 8];
fast = base;

cases = struct('name', {}, 'data', {}, 'settings', {}, 'sign_restr', {}, ...
    'n_resp', {}, 'use_bx', {}, 'bx_zeros', {}, 'restricted', {}, 'outliers', {}, 'outlier_eq', {});

cases(end+1) = mk('nz_baseline', base);
% The settings of BLP_Gibbs_linear_NZ_run.m (check_reference.m compares the two)
c = mk('nz_run_script', set(base, 9, 1)); c.sign_restr = [1; -1; -1; 1]; c.restricted = true;
c.outliers = [2020.25 2020.5]; c.outlier_eq = [0 0; 1 1; 0 0; 0 0];   % Covid, GDP equation
cases(end+1) = c;
cases(end+1) = mk('nz_normalize', set(fast, 9, 1));
cases(end+1) = mk('nz_iv', set(fast, 10, 1));
cases(end+1) = mk('nz_piger_stockwell', set(fast, 6, 1));
cases(end+1) = mk('nz_no_leads_no_trend', set(set(fast, 7, 0), 5, 0));
cases(end+1) = mk('nz_sign_asymmetry', set(fast, 8, 1));
cases(end+1) = mk('nz_sign_asymmetry_iv', set(set(fast, 8, 1), 10, 1));
cases(end+1) = mk('nz_uninformative', set(fast, 11, 0));
cases(end+1) = mk('nz_iv_uninformative', set(set(fast, 10, 1), 11, 0));
cases(end+1) = mk('nz_no_impact_prior', set(fast, 12, 0));
cases(end+1) = mk('nz_iv_no_impact_prior', set(set(fast, 10, 1), 12, 0));
cases(end+1) = mk('nz_peak_3', set(fast, 18, 3));
cases(end+1) = mk('nz_peak_0', set(fast, 18, 0));
cases(end+1) = mk('nz_lambda_smooth_2', set(fast, 20, 2));
cases(end+1) = mk('nz_lambda_smooth_12', set(fast, 20, 12));
cases(end+1) = mk('nz_scc_lags_4', set(fast, 19, 4));
cases(end+1) = mk('nz_scc_lags_10', set(fast, 19, 10));
cases(end+1) = mk('nz_iv_scc_lags_3', set(set(fast, 10, 1), 19, 3));
cases(end+1) = mk('nz_piger_stockwell_scc_lags_4', set(set(fast, 6, 1), 19, 4));
cases(end+1) = mk('nz_prior_only', set(fast, 13, 1));
cases(end+1) = mk('nz_prior_only_no_impact_prior', set(set(fast, 13, 1), 12, 0));
c = mk('nz_outliers', fast); c.outliers = [2020.25 2020.5 2009]; c.outlier_eq = [0 0 1; 1 1 1; 0 0 1; 0 1 1];
cases(end+1) = c;
% With LP-IV the first equation's dummies also enter the first stage
c = mk('nz_iv_outliers', set(fast, 10, 1)); c.outliers = [2020.25 2020.5]; c.outlier_eq = ones(4, 2);
cases(end+1) = c;
c = mk('nz_sign_restrictions', fast); c.sign_restr = [1; -1; -1; 1]; c.restricted = true;
cases(end+1) = c;
cases(end+1) = mk('nz_no_proxy', set(set(fast, 4, 0), 12, 0));
c = mk('nz_single_response_no_bx', set(set(fast, 4, 0), 12, 0)); c.n_resp = 1; c.use_bx = false; c.sign_restr = 0;
cases(end+1) = c;
c = mk('nz_bx_with_zeros', fast); c.bx_zeros = true;
cases(end+1) = c;
m = fast; m(2) = 60; m(3) = 1;
c = mk('synthetic_monthly', m); c.data = 'synthetic_monthly'; c.n_resp = 3; c.sign_restr = [0; 0; 0];
cases(end+1) = c;
% Monthly with a year of lagged disturbances (the monthly prior on them)
m = set(m, 19, 12);
c = mk('synthetic_monthly_scc_lags_12', m); c.data = 'synthetic_monthly'; c.n_resp = 3; c.sign_restr = [0; 0; 0];
cases(end+1) = c;
end

function c = mk(name, settings)
c = struct('name', name, 'data', 'nz', 'settings', settings, 'sign_restr', [0; 0; 0; 0], ...
    'n_resp', 4, 'use_bx', true, 'bx_zeros', false, 'restricted', false, ...
    'outliers', zeros(1, 0), 'outlier_eq', zeros(4, 0));
end

function s = set(s, idx, val)
s(idx) = val;
end
