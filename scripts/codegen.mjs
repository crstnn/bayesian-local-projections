// Regenerates the C code and the MATLAB test results after the MATLAB code
// changes, then checks them. Needs MATLAB with MATLAB Coder.
//
//   npm run codegen                  everything (about 10 minutes plus tests)
//   npm run codegen -- --no-tests    skip the backend tests at the end
//   npm run codegen -- --lib-only    only regenerate the C (no reference check or fixtures)
//
// Steps:
//   1. MATLAB (headless): build_codegen('all') generates the MEX and the C in
//      server/blp_c/generated; check_reference() compares the unchanged run
//      script with the web tool's entry point (must be identical);
//      export_fixtures() and export_regimes_fixtures() run every test case in
//      MATLAB and as MEX and write server/tests/fixtures and fixtures_regimes.
//   2. Compiles the generated C (server/blp_c/build_lib.py).
//   3. Runs the backend tests against the new C and fixtures.
//
// Works on Windows, macOS and Linux. MATLAB is taken from the MATLAB
// environment variable (path to the matlab executable), else PATH, else the
// usual install folders (newest release first):
//   Windows  %ProgramFiles%\MATLAB\R20xxy\bin\matlab.exe
//   macOS    /Applications/MATLAB_R20xxy.app/bin/matlab (or ~/Applications)
//   Linux    /usr/local/MATLAB/R20xxy/bin/matlab (or /opt/MATLAB)
import { existsSync, readdirSync } from 'node:fs';
import { homedir } from 'node:os';
import { dirname, join } from 'node:path';
import { isWindows, NO_VENV, onPath, root, run, server, venvPython } from './lib.mjs';

const args = new Set(process.argv.slice(2));
const libOnly = args.has('--lib-only');
const runTests = !args.has('--no-tests') && !libOnly;

function findMatlab() {
  if (process.env.MATLAB) {
    if (existsSync(process.env.MATLAB)) return process.env.MATLAB;
    console.error(`MATLAB is set to ${process.env.MATLAB}, which doesn't exist.`);
    process.exit(1);
  }
  // On Windows PATH may hold matlab.bat or matlab.exe; Node won't start a .bat
  // directly, so use the matlab.exe next to whichever is found.
  for (const hit of onPath('matlab')) {
    if (!isWindows || hit.toLowerCase().endsWith('.exe')) return hit;
    const exe = join(dirname(hit), 'matlab.exe');
    if (existsSync(exe)) return exe;
  }
  const releases = (dir, toExe) => (existsSync(dir) ? readdirSync(dir) : [])
    .filter((n) => /R20\d\d[ab]/.test(n)).sort().reverse().map((n) => toExe(join(dir, n)));
  const candidates = isWindows
    ? releases(join(process.env.ProgramFiles ?? 'C:\\Program Files', 'MATLAB'), (d) => join(d, 'bin', 'matlab.exe'))
    : (process.platform === 'darwin' ? ['/Applications', join(homedir(), 'Applications')]
                                     : ['/usr/local/MATLAB', '/opt/MATLAB'])
      .flatMap((dir) => releases(dir, (d) => join(d, 'bin', 'matlab')));
  return candidates.find(existsSync);
}

const matlab = findMatlab();
if (!matlab) {
  console.error('MATLAB not found. Put it on PATH, or set MATLAB to the matlab executable:\n'
    + '  Windows (PowerShell): $env:MATLAB = "C:\\Program Files\\MATLAB\\R2026a\\bin\\matlab.exe"; npm run codegen\n'
    + '  macOS:  MATLAB=/Applications/MATLAB_R2026a.app/bin/matlab npm run codegen\n'
    + '  Linux:  MATLAB=/usr/local/MATLAB/R2026a/bin/matlab npm run codegen');
  process.exit(1);
}
// MATLAB calls Python (scripts/source_hash.py) through codegen-tools/python_cmd.m.
if (!existsSync(venvPython)) {
  console.error(NO_VENV);
  process.exit(1);
}
console.log(`MATLAB: ${matlab}\nPython: ${venvPython}`);

// One MATLAB session. A failed assert makes matlab -batch exit non-zero, which stops here.
const batch = libOnly
  ? "build_codegen('lib');"
  : [
      "build_codegen('all');",
      'r = check_reference();',
      "d = cell2mat(struct2cell(r)); assert(all(d == 0), 'check_reference: the entry point no longer matches the run script (max difference %g)', max(d));",
      'f = export_fixtures();',
      "bad = f([f.max_rel_diff] > 1e-4); assert(isempty(bad), 'export_fixtures: MEX differs from MATLAB in %s', strjoin({bad.name}, ', '));",
      'g = export_regimes_fixtures();',
      // 1e-2: with the flat prior the threshold sits at its bound, where the classical LP is ill-conditioned (about 2e-3)
      "bad = g([g.max_rel_diff] > 1e-2); assert(isempty(bad), 'export_regimes_fixtures: MEX differs from MATLAB in %s', strjoin({bad.name}, ', '));",
    ].join(' ');

console.log(`\n=== ${libOnly ? 'MATLAB: generate C' : 'MATLAB: generate C, check against the run script, export test results'}`);
run(matlab, ['-batch', batch], { cwd: join(root, 'codegen-tools'), env: { ...process.env, BLP_PYTHON: venvPython } });

console.log('\n=== Compile the generated C');
run(venvPython, [join('blp_c', 'build_lib.py')], { cwd: server });

if (runTests) {
  console.log('\n=== Backend tests (C library and API against the new MATLAB results)');
  run(venvPython, ['-m', 'pytest', 'tests', '-q'], { cwd: server });
}

console.log(`
Done. Commit the MATLAB change first, then the regenerated files:
  git add server/blp_c/generated server/tests/fixtures server/tests/fixtures_regimes
  git commit -m "build(codegen): regenerate C and fixtures"`);
