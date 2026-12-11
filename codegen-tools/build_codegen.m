function build_codegen(target)
%BUILD_CODEGEN  Generate code for the BLP web tool with MATLAB Coder.
%
%   build_codegen('mex')  builds blp_webtool_entry_mex in ./build/mex for
%                         checking generated code against MATLAB.
%   build_codegen('lib')  generates portable C source for 64-bit Linux and
%                         copies it to ../server/blp_c/generated.
%   build_codegen('all')  does both (default).
%
%   Replaces the MATLAB Coder GUI and the Linux VM: only C source is
%   generated here; it is compiled with gcc on the target (Docker build/CI).

if nargin < 1
    target = 'all';
end

here = fileparts(mfilename('fullpath'));
root = fileparts(here);
code_dir = fullfile(root, 'matlab');
addpath(code_dir, fullfile(code_dir, '_func'), here);
csrc = fullfile(here, 'c');

% Upper bounds match the web tool's limits: T unbounded, N <= 5, nbx <= 5,
% at most 12 outlier dates. The library has two entry points: the linear
% model (blp_webtool_entry.m) and the state-dependent one (blp_regimes_entry.m).
args = {coder.typeof(0, [Inf 5], [1 1]), ...  % endog
        coder.typeof(0, [Inf 1], [1 0]), ...  % shock
        coder.typeof(0, [Inf 5], [1 1]), ...  % bx
        coder.typeof(0, [5 1],   [1 0]), ...  % sign_restr
        zeros(1, 20), ...                     % settings
        coder.typeof(0, [Inf 12], [1 1]), ... % dummies
        coder.typeof(0, [5 12],  [1 1])};     % dummy_eq
% The state-dependent model: the same inputs plus the transition variable
rargs = [args(1:2), {coder.typeof(0, [Inf 1], [1 0])}, args(3:4), {zeros(1, 22)}, args(6:7)];

if any(strcmp(target, {'mex', 'all'}))
    cfg = coder.config('mex');
    apply_common(cfg, csrc);
    out = fullfile(here, 'build', 'mex');
    if ~exist(out, 'dir'), mkdir(out); end
    fprintf('Building MEX in %s\n', out);
    codegen('-config', cfg, 'blp_webtool_entry', '-args', args, ...
        '-d', fullfile(out, 'codegen'), '-o', fullfile(out, 'blp_webtool_entry_mex'), '-report');
    codegen('-config', cfg, 'blp_regimes_entry', '-args', rargs, ...
        '-d', fullfile(out, 'codegen_regimes'), '-o', fullfile(out, 'blp_regimes_entry_mex'), '-report');
end

if any(strcmp(target, {'lib', 'all'}))
    cfg = coder.config('dll');
    apply_common(cfg, csrc);
    cfg.TargetLang = 'C';
    cfg.GenCodeOnly = true;
    cfg.HardwareImplementation.ProdHWDeviceType = 'Intel->x86-64 (Linux 64)';
    % Plain C, no SSE/AVX intrinsics, so the library also builds on ARM
    % (Apple silicon, ARM Linux); 'Auto' would choose SSE2 for this target.
    cfg.InstructionSetExtensions = 'None';
    cfg.SupportNonFinite = true;
    cfg.FilePartitionMethod = 'MapMFileToCFile';
    % Bounds and size checks in the generated library: an out-of-range
    % index stops the run (the backend isolates each run in its own process)
    % instead of silently writing past an array.
    cfg.RuntimeChecks = true;
    % Matrix products, Cholesky and LU go to OpenBLAS: forming X'X in each
    % coefficient draw is half the run time in Coder's own loops.
    cfg.CustomBLASCallback = 'openblas_blas';
    cfg.CustomLAPACKCallback = 'openblas_lapack';
    out = fullfile(here, 'build', 'lib');
    fprintf('Generating C source in %s\n', out);
    % One library with both entry points (they share the _func code); it is
    % named after the first, so its initialize/terminate functions keep their names
    codegen('-config', cfg, 'blp_webtool_entry', '-args', args, 'blp_regimes_entry', '-args', rargs, '-d', out, '-report');

    % Package every source/header the build needs (including MATLAB's
    % shared headers) into one flat folder.
    zipfile = fullfile(here, 'build', 'blp_c.zip');
    if exist(zipfile, 'file'), delete(zipfile); end
    s = load(fullfile(out, 'buildInfo.mat'));
    packNGo(s.buildInfo, 'packType', 'flat', 'fileName', zipfile);

    dest = fullfile(root, 'server', 'blp_c', 'generated');
    if exist(dest, 'dir'), rmdir(dest, 's'); end
    mkdir(dest);
    unzip(zipfile, dest);
    % Keep only what gcc needs: the example main and MATLAB-only artefacts
    % are not part of the library.
    junk = [dir(fullfile(dest, '*.mat')); dir(fullfile(dest, 'main.*')); ...
            dir(fullfile(dest, '*.mk')); dir(fullfile(dest, '*.bat')); ...
            dir(fullfile(dest, '*.def')); dir(fullfile(dest, '*.tmw')); ...
            dir(fullfile(dest, 'lapacke.h'))];  % MATLAB's copy: the build uses OpenBLAS's own
    for f = junk'
        delete(fullfile(f.folder, f.name));
    end
    write_source_hash(root, dest);
    fprintf('Generated C copied to %s\n', dest);
end
end

function apply_common(cfg, csrc)
cfg.CustomSource = fullfile(csrc, 'blp_progress.c');
cfg.CustomInclude = csrc;
cfg.CustomHeaderCode = '#include "blp_progress.h"';
cfg.EnableOpenMP = false;
cfg.EnableAutoParallelization = false;
cfg.GenerateReport = true;
end

function write_source_hash(root, dest)
% Record the hash of the MATLAB sources the C was generated from, so CI can
% fail when the MATLAB changes without regenerating the C.
[status, txt] = system(python_cmd(fullfile(root, 'scripts', 'source_hash.py')));
if status ~= 0
    error('build_codegen:hash', 'source_hash.py failed: %s', txt);
end
fid = fopen(fullfile(dest, 'SOURCE_HASH'), 'w');
fprintf(fid, '%s\n', strtrim(txt));
fclose(fid);
end
