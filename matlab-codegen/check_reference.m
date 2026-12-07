function report = check_reference()
%CHECK_REFERENCE  Test layer L0: the NZ run script, unchanged, vs
%   blp_webtool_entry running in MATLAB with the same settings. Both call
%   blp_estimate.m, so this checks the web tool's mapping of its settings.
%
%   Runs BLP_Gibbs_linear_NZ_run.m from a temporary copy of the code folder
%   (it writes results.txt and opens figures), then compares its LP and BLP
%   bands, serial-correlation moments and summary statistics with the entry
%   point's output. Differences should be at floating-point level.

here = fileparts(mfilename('fullpath'));
root = fileparts(here);
src = fullfile(root, 'linear-blp-matlab-code');
work = fullfile(tempdir, 'blp_l0_reference');
if exist(work, 'dir'), rmdir(work, 's'); end
copyfile(src, work);

set(groot, 'defaultFigureVisible', 'off');
cleanup = onCleanup(@() set(groot, 'defaultFigureVisible', 'on'));
old = cd(work);                       % here, not in run_script: the script's
ref = run_script(work);               % `clear all` would discard an onCleanup
cd(old);
close all force;

% Same configuration as the run script (unit-normalized responses, impact
% sign restrictions, Covid dummies in the GDP equation, 25/475 draws, seed 9999).
addpath(here, fullfile(src, '_func'), src);
c = fixture_cases();
c = c(strcmp({c.name}, 'nz_run_script'));
in = fixture_inputs(c, root);
[R, S] = blp_webtool_entry(in.endog, in.shock, in.bx, in.sign_restr, in.settings, in.dummies, in.dummy_eq);

w = size(ref.irfs, 2); N = size(ref.sc_pe, 2);
blk = @(i, width, offset) R(:, offset + (i-1)*width + (1:width));
got.irfs = blk(1, w, 0);  got.irfs_lower = blk(2, w, 0);  got.irfs_upper = blk(3, w, 0);
got.Bayes_irfs = blk(4, w, 0);  got.Bayes_irfs_lower = blk(6, w, 0);  got.Bayes_irfs_upper = blk(7, w, 0);
o = 7*w;
got.sc_pe = blk(1, N, o);  got.sc_lower = blk(2, N, o);  got.sc_upper = blk(3, N, o);
got.avg_corrhmm = S(1);  got.avg_corrmm = S(2);  got.avg_corr2mm = S(3);  got.sc_orders = S(8:10);

report = struct();
for f = fieldnames(got)'
    a = ref.(f{1}); b = got.(f{1});
    report.(f{1}) = max(abs(a(:) - b(:)));
    fprintf('%-18s max|diff| = %.3g\n', f{1}, report.(f{1}));
end
end

function ref = run_script(work)
% Run the script in this function's workspace (its `clear all` only clears
% this workspace) and return the variables to compare.
evalc('run(fullfile(work, ''BLP_Gibbs_linear_NZ_run.m''))');
ref = struct('irfs', est.irfs, 'irfs_lower', est.irfs_lower, 'irfs_upper', est.irfs_upper, ...
    'Bayes_irfs', est.Bayes_irfs, 'Bayes_irfs_lower', est.Bayes_irfs_lower, 'Bayes_irfs_upper', est.Bayes_irfs_upper, ...
    'sc_pe', est.sc_pe, 'sc_lower', est.sc_lower, 'sc_upper', est.sc_upper, ...
    'avg_corrhmm', est.avg_corrhmm, 'avg_corrmm', est.avg_corrmm, 'avg_corr2mm', est.avg_corr2mm, ...
    'sc_orders', est.sc_orders);
end
