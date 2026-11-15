function cases = fixture_cases()
%FIXTURE_CASES  Option combinations covered by the MATLAB-vs-backend tests.
%
%   Each case has: name, data ('nz' or 'synthetic_monthly'), settings (see
%   blp_webtool_entry), sign_restr, n_resp (number of NZ responses used),
%   use_bx, bx_zeros and restricted (true when sign restrictions make the
%   chain path-dependent, so only statistical closeness is expected).

% settings: p h_max monthly proxy_first trend ps_ld leads sign_asym normalize
%           iv smoothing impact_prior prior_only seed N0 MM progress_every peak
base = [4 20 0 1 1 0 1 0 0 0 1 1 0 9999 500 1500 50 0];
fast = base; fast(15:16) = [100 300];

cases = struct('name', {}, 'data', {}, 'settings', {}, 'sign_restr', {}, ...
    'n_resp', {}, 'use_bx', {}, 'bx_zeros', {}, 'restricted', {});

cases(end+1) = mk('nz_baseline', base);
cases(end+1) = mk('nz_normalize', set(fast, 9, 1));
cases(end+1) = mk('nz_iv', set(fast, 10, 1));
cases(end+1) = mk('nz_piger_stockwell', set(fast, 6, 1));
cases(end+1) = mk('nz_no_leads_no_trend', set(set(fast, 7, 0), 5, 0));
cases(end+1) = mk('nz_sign_asymmetry', set(fast, 8, 1));
cases(end+1) = mk('nz_sign_asymmetry_iv', set(set(fast, 8, 1), 10, 1));
cases(end+1) = mk('nz_uninformative', set(fast, 11, 0));
cases(end+1) = mk('nz_peak_3', set(fast, 18, 3));
cases(end+1) = mk('nz_prior_only', set(fast, 13, 1));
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
end

function c = mk(name, settings)
c = struct('name', name, 'data', 'nz', 'settings', settings, 'sign_restr', [0; 0; 0; 0], ...
    'n_resp', 4, 'use_bx', true, 'bx_zeros', false, 'restricted', false);
end

function s = set(s, idx, val)
s(idx) = val;
end
