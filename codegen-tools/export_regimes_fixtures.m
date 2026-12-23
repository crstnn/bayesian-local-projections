function report = export_regimes_fixtures(names)
%EXPORT_REGIMES_FIXTURES  Run the state-dependent model's test cases in MATLAB
%   and as MEX (test layer L1) and write the MATLAB results to
%   ../server/tests/fixtures_regimes/<case>.json.
%
%   export_regimes_fixtures()               all cases below
%   export_regimes_fixtures({'regimes_nz'}) selected cases only
%
%   Requires build_codegen('mex') first. Every case uses the NZ data of
%   BLP_Gibbs_regimes_NZ_run.m (cyclical debt as the transition variable)
%   with the web tool's 25 burn-in and 475 retained draws.

here = fileparts(mfilename('fullpath'));
root = fileparts(here);
code_dir = fullfile(root, 'matlab');
addpath(code_dir, fullfile(code_dir, '_func'), here, fullfile(here, 'build', 'mex'));
out_dir = fullfile(root, 'server', 'tests', 'fixtures_regimes');
if ~exist(out_dir, 'dir'), mkdir(out_dir); end

cases = regimes_cases();
if nargin >= 1
    cases = cases(ismember({cases.name}, names));
end

[status, src_hash] = system(python_cmd(fullfile(root, 'scripts', 'source_hash.py')));
if status ~= 0, error('export_regimes_fixtures:hash', 'source_hash.py failed: %s', src_hash); end
src_hash = strtrim(src_hash);

data = xlsread(fullfile(code_dir, 'data_NZ.xlsx'), 'Main');
time = data(:,1);
data = data(find(time == 2000.25):find(time == 2025.75), :);
nz = struct('dates', data(:,1), 'endog', [data(:,2), data(:,4:6)], 'shock', data(:,8), ...
    'tv', data(:,15), 'bx', data(:,10:12));

report = struct('name', {}, 'max_abs_diff', {}, 'max_rel_diff', {}, 'matlab_s', {}, 'mex_s', {});
for c = cases(:)'
    endog = nz.endog(:, c.responses);
    bx = nz.bx(:, 1:c.n_bx);
    sign_restr = c.sign_restr(:);
    dummies = zeros(numel(nz.dates), 0); dummy_eq = zeros(numel(c.responses), 0);
    if c.covid
        dummies = double([nz.dates == 2020.25, nz.dates == 2020.5]);
        dummy_eq = zeros(numel(c.responses), 2);
        dummy_eq(c.responses == 2, :) = 1;   % the GDP equation, as in the run script
    end
    args = {endog, nz.shock, nz.tv, bx, sign_restr, c.settings, dummies, dummy_eq};

    tic; [R, W, G, S] = blp_regimes_entry(args{:}); t_ml = toc;
    tic; [R2, W2, G2, S2] = blp_regimes_entry_mex(args{:}); t_mex = toc;

    shown_R = 1:size(R, 2); shown_S = 1:numel(S);
    if c.settings(23)
        % No fit to the data, so the serial correlations are rounding noise (and never shown)
        shown_R = 1:(size(R, 2) - 9*size(endog, 2)); shown_S = 1:12;
    end
    a = [reshape(R(:, shown_R), [], 1); W(:); G(:); S(shown_S)'];
    b = [reshape(R2(:, shown_R), [], 1); W2(:); G2(:); S2(shown_S)'];
    d = abs(a - b);
    if ~isequal(size(a), size(b)) || ~isequal(isnan(a), isnan(b))
        d = Inf;
    end
    scale = max(abs(a), 1e-12);
    r = struct('name', c.name, 'max_abs_diff', max(d), 'max_rel_diff', max(d ./ scale), ...
        'matlab_s', t_ml, 'mex_s', t_mex);
    report(end+1) = r; %#ok<AGROW>
    fprintf('%-28s  MATLAB %6.1fs  MEX %6.1fs  max|diff| %.3g  max rel %.3g\n', ...
        c.name, t_ml, t_mex, r.max_abs_diff, r.max_rel_diff);

    fx = struct();
    fx.name = c.name;
    fx.restricted = any(sign_restr ~= 0);
    fx.meta = struct('matlab_version', version, 'source_hash', src_hash, ...
        'generated', char(datetime('now', 'TimeZone', 'UTC', 'Format', 'yyyy-MM-dd''T''HH:mm:ss''Z''')), ...
        'matlab_seconds', t_ml, 'mex_seconds', t_mex, 'mex_max_abs_diff', r.max_abs_diff);
    fx.inputs = struct('dates', mat(nz.dates), 'endog', mat(endog), 'shock', mat(nz.shock), ...
        'transition', mat(nz.tv), 'bx', mat(bx), 'sign_restr', mat(sign_restr), 'settings', mat(c.settings), ...
        'dummies', mat(dummies), 'dummy_eq', mat(dummy_eq));
    fx.outputs = struct('R', mat(R), 'W', mat(W), 'G', mat(G), 'S', mat(S));
    fid = fopen(fullfile(out_dir, [c.name '.json']), 'w');
    fprintf(fid, '%s', jsonencode(fx, 'PrettyPrint', true));
    fclose(fid);
end
end

function cases = regimes_cases()
% Settings: see blp_regimes_entry.m.
%      p h  mo tr ps le no ip seed  N0 MM  pe  est lvl  lv flat cen  c  gam pk K ls po px
base = [4 20 0  1  1  1  1  1  9999 25 475 20  1   1   0  0    1    0  3  -1  1  8  0  1];
nzr = struct('responses', 1:4, 'n_bx', 3, 'sign_restr', [1 -1 -1 1], 'covid', true);
cases = [
    mk('regimes_nz',                 nzr, base)                           % the run script's settings
    mk('regimes_fixed_value',        nzr, set(base, 13, 0))               % threshold fixed at 0
    mk('regimes_fixed_pct_gamma_1_5', nzr, set(base, [13 14 15 19], [0 2 30 1.5]))
    mk('regimes_flat_prior',         nzr, set(base, [16 17], [1 0]))
    mk('regimes_centre_pct_gamma_0_5', nzr, set(base, [14 17 18 19], [0 2 50 0.5]))
    mk('regimes_levels_h12',         setf(nzr, 'covid', false), set(base, [2 4 5 7], [12 0 0 0]))
    mk('regimes_two_responses',      struct('responses', [1 2], 'n_bx', 0, 'sign_restr', [1 0], 'covid', false), ...
                                     set(base, [2 20 21 22], [12 0 3 4]))
    mk('regimes_no_proxy',           struct('responses', [1 2], 'n_bx', 0, 'sign_restr', [0 0], 'covid', false), ...
                                     set(base, [2 7 8 24], [12 0 0 0]))
    mk('regimes_no_impact_prior',    struct('responses', [1 2], 'n_bx', 0, 'sign_restr', [0 0], 'covid', false), ...
                                     set(base, [2 7 8], [12 0 0]))
    mk('regimes_prior_only',         setf(nzr, 'covid', false), set(base, [2 13 14 17 23], [12 0 0 0 1]))
];
end

function c = mk(name, data, settings)
c = data; c.name = name; c.settings = settings;
c = orderfields(c);
end

function v = set(v, idx, vals)
v(idx) = vals;
end

function s = setf(s, field, value)
s.(field) = value;
end

function m = mat(x)
% Matrices as {shape, column-major data} so Python can rebuild them exactly.
m = struct('shape', size(x), 'data', {reshape(x, 1, [])});
if isempty(x)
    m.data = {};
end
end
