function report = export_fixtures(names)
%EXPORT_FIXTURES  Run every fixture case in MATLAB and as MEX (test layer L1)
%   and write the MATLAB results to ../server/tests/fixtures/<case>.json.
%
%   export_fixtures()          all cases in fixture_cases.m
%   export_fixtures({'nz_iv'}) selected cases only
%
%   Requires build_codegen('mex') first. The JSON files are the reference
%   for the backend tests (layers L2 and L3), which run in CI without MATLAB.

here = fileparts(mfilename('fullpath'));
root = fileparts(here);
code_dir = fullfile(root, 'linear-blp-matlab-code');
addpath(code_dir, fullfile(code_dir, '_func'), here, fullfile(here, 'build', 'mex'));
out_dir = fullfile(root, 'server', 'tests', 'fixtures');
if ~exist(out_dir, 'dir'), mkdir(out_dir); end

cases = fixture_cases();
if nargin >= 1
    cases = cases(ismember({cases.name}, names));
end

[status, src_hash] = system(python_cmd(fullfile(root, 'scripts', 'source_hash.py')));
if status ~= 0, error('export_fixtures:hash', 'source_hash.py failed: %s', src_hash); end
src_hash = strtrim(src_hash);

report = struct('name', {}, 'max_abs_diff', {}, 'max_rel_diff', {}, 'matlab_s', {}, 'mex_s', {});
for c = cases
    in = fixture_inputs(c, root);
    args = {in.endog, in.shock, in.bx, in.sign_restr, in.settings, in.dummies, in.dummy_eq};

    tic; [R, S] = blp_webtool_entry(args{:}); t_ml = toc;
    tic; [R2, S2] = blp_webtool_entry_mex(args{:}); t_mex = toc;

    d = abs([R(:); S(:)] - [R2(:); S2(:)]);   % NaN (an undefined statistic) is skipped by max below
    if ~isequal(isnan([R(:); S(:)]), isnan([R2(:); S2(:)]))
        d(:) = Inf;                           % but it must be NaN in the same places
    end
    scale = max(abs([R(:); S(:)]), 1e-12);
    r = struct('name', c.name, 'max_abs_diff', max(d), 'max_rel_diff', max(d ./ scale), ...
        'matlab_s', t_ml, 'mex_s', t_mex);
    report(end+1) = r; %#ok<AGROW>
    fprintf('%-28s  MATLAB %6.1fs  MEX %6.1fs  max|diff| %.3g  max rel %.3g\n', ...
        c.name, t_ml, t_mex, r.max_abs_diff, r.max_rel_diff);

    fx = struct();
    fx.name = c.name;
    fx.restricted = c.restricted;
    fx.meta = struct('matlab_version', version, 'source_hash', src_hash, ...
        'generated', char(datetime('now', 'TimeZone', 'UTC', 'Format', 'yyyy-MM-dd''T''HH:mm:ss''Z''')), ...
        'matlab_seconds', t_ml, 'mex_seconds', t_mex, 'mex_max_abs_diff', r.max_abs_diff);
    fx.inputs = struct('dates', mat(in.dates), 'endog', mat(in.endog), 'shock', mat(in.shock), ...
        'bx', mat(in.bx), 'sign_restr', mat(in.sign_restr), 'settings', mat(in.settings), ...
        'dummies', mat(in.dummies), 'dummy_eq', mat(in.dummy_eq));
    fx.outputs = struct('R', mat(R), 'S', mat(S));
    fid = fopen(fullfile(out_dir, [c.name '.json']), 'w');
    fprintf(fid, '%s', jsonencode(fx, 'PrettyPrint', true));
    fclose(fid);
end
end

function m = mat(x)
% Matrices as {shape, column-major data} so Python can rebuild them exactly.
m = struct('shape', size(x), 'data', {reshape(x, 1, [])});
if isempty(x)
    m.data = {};
end
end
