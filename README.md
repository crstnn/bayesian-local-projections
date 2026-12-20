# Bayesian Local Projections web tool

A web tool for the Bayesian local projections (BLP) of Javed and Morley (2026):
impulse responses with shape priors and a control for serial correlation in the
projection errors, with classical LP for comparison. Users enter their own data
and/or FRED series, choose the specification and priors, and get impulse
responses, prior simulations and serial-correlation diagnostics. With a
transition variable it estimates the paper's state-dependent model instead:
responses in two regimes, with the threshold between them estimated or imposed.

Estimation runs the original MATLAB implementation, compiled to C with MATLAB Coder.
No MATLAB is needed to build or run the site.

Live at <https://bayesianlocalprojections.com/> (site on GitHub
Pages, estimation on Google Cloud Run; see [docs/DEPLOYMENT.md](docs/DEPLOYMENT.md)).

## Layout

| Path | What |
|---|---|
| `matlab/` | Original MATLAB implementation (source of truth). Coder-related edits: `docs/MATLAB_CODER_CHANGES.md` |
| `codegen-tools/` | Entry points for the web tool (linear and state-dependent), code generation and test-fixture scripts (need MATLAB + MATLAB Coder) |
| `server/blp_c/generated/` | Generated C (committed; regenerate, don't edit) |
| `server/blp_api/` | Flask API: FRED proxy, data alignment, validation, streamed estimation runs |
| `server/tests/` | Unit tests and the MATLAB-vs-backend closeness tests, with MATLAB result fixtures |
| `blp-app/` | React 19 + Vite + MUI + Plotly frontend |
| `.github/workflows/` | CI, releases, Cloud Run and GitHub Pages deploys |
| `infra/gcp-setup.sh`, `docs/DEPLOYMENT.md` | Google Cloud setup and operations |
| `docs/PERFORMANCE.md` | Run times on Cloud Run, the speed-ups made, and what FRED adds |

## Local development

Backend (Python 3.12+, a C compiler: gcc or clang on macOS/Linux, MinGW gcc on
Windows; and OpenBLAS: `apt-get install libopenblas-dev liblapacke-dev`,
`brew install openblas`, or on Windows `python server/blp_c/fetch_openblas.py`).
Create the virtualenv in `server/.venv` (the top-level npm scripts look for it
there) and activate it:

```bash
cd server
python3 -m venv .venv              # Windows: py -m venv .venv
source .venv/bin/activate          # Windows: .venv\Scripts\activate
```

Then, with it active, on any OS:

```bash
pip install -r requirements-dev.txt
python blp_c/build_lib.py          # compiles the generated C into blp_c/build/
python -m pytest tests             # includes the MATLAB closeness tests
python wsgi.py                     # http://localhost:8080, settings from .env.development
```

Put your FRED API key in `server/.env` (gitignored): `FRED_API_KEY=...`

Frontend (Node 22.12+):

```bash
cd blp-app
npm install
npm run dev                         # http://localhost:5173, settings from .env.development
```

Once both are set up, `npm install` then `npm run dev` at the top level runs the
two together, with labelled output. The site updates in the browser as you save,
and the API restarts when a Python file changes (rebuild the C library yourself
after regenerating it). Ctrl+C stops both.

## Configuration

Both apps read per-environment env files: committed `.env.development` and
`.env.production` for non-secret settings, a gitignored file for secrets and
personal overrides (`server/.env`; `blp-app/.env.local`), and `.env.example`
documenting every setting. Real environment variables always win. Details and a
"what to edit" table: `docs/DEPLOYMENT.md`, "Configuration files".

## When the MATLAB code changes

Needs MATLAB with MATLAB Coder (found on `PATH`, in the `MATLAB` environment
variable, or in the usual install folder) and the backend set up as above.

1. Put the new files in `matlab/`. If anything fails to compile,
   see the rules in `docs/MATLAB_CODER_CHANGES.md`. The estimation is in
   `blp_estimate.m` (`blp_regimes_estimate.m` for the state-dependent model),
   which both run scripts and the web tool call, with every default in
   `blp_defaults.m`, so nothing needs mirroring; only a new setting the web tool
   should expose needs adding to its entry point in `codegen-tools/`
   (`blp_webtool_entry.m` or `blp_regimes_entry.m`), to
   `server/blp_api/options.py` and to the web app's Specification step.
2. From the top level:
   ```bash
   npm run codegen
   ```
   This runs MATLAB without its window and takes about 40 minutes plus tests:
   * generates the MEX and the C (`server/blp_c/generated/`);
   * **L0:** runs the NZ run script and the web tool's entry point, and
     stops unless every result is identical;
   * **L1:** runs every test case in MATLAB and as MEX, stops if they disagree,
     and writes the MATLAB results the backend is tested against
     (`server/tests/fixtures/`, and `fixtures_regimes/` for the
     state-dependent model);
   * compiles the C and runs the backend tests against those results.

   `npm run codegen -- --no-tests` skips the last step; `-- --lib-only` only
   regenerates the C. The same steps by hand, in MATLAB from `codegen-tools/`:
   `build_codegen('all')`, `check_reference()`, `export_fixtures()`,
   `export_regimes_fixtures()`.
3. Commit the MATLAB change, then the regenerated C and fixtures separately,
   e.g. `build(codegen): regenerate C and fixtures`.
4. CI fails if the C or the fixtures are older than the MATLAB sources
   (`scripts/source_hash.py`), and checks the backend against the new fixtures.

How it works: MATLAB Coder's `codegen` command turns the entry point and the
code it calls into portable C for 64-bit Linux, generated on any OS (no Linux
machine or VM needed); `packNGo` collects the sources and headers into one
folder, which is committed. The server compiles it with gcc and needs no MATLAB. Matrix products and
factorisations in the generated C call OpenBLAS (`codegen-tools/openblas_blas.m`,
`openblas_lapack.m`), on one thread.

## Commits and releases

[Conventional Commits](https://www.conventionalcommits.org/), checked by commitlint
locally (husky) and in CI. Scopes: `matlab`, `codegen`, `c`, `api`, `data`, `ui`,
`tests`, `ci`, `deploy`, `docs`, `deps`, `release`.

Breaking changes get a `!` (`feat(api)!: ...`) and a line starting
`BREAKING CHANGE:` that says what breaks, both in the PR description and in each
`!` commit; the Commitlint check enforces it on PRs. Merges are squash or rebase
(no merge commits), so every commit on `main` is a conventional commit.

`main` only accepts pull requests, merged once CI and Commitlint pass: work on a
branch, open a PR, and merge it when the checks are green.

The API and the site are versioned separately. On every merge to `main`,
`scripts/release.sh` bumps the version of each part whose files changed, updates
its `CHANGELOG.md`, commits once to `main` and tags `api-v<version>` /
`web-v<version>`. That release commit then runs CI and, once it passes, deploys
the versions it tagged. See [docs/DEPLOYMENT.md](docs/DEPLOYMENT.md#releases).

## Citation

Javed, N. and Morley, J. (2026), "Diminishing Monetary Potency under Fiscal
Dominance: A Bayesian Local Projections Perspective", RBNZ Discussion Paper
(forthcoming).
