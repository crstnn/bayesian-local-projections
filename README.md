# Bayesian Local Projections web tool

A web tool for the Bayesian local projections (BLP) of Javed and Morley (2026):
impulse responses with shape priors and a control for serial correlation in the
projection errors, with classical LP for comparison. Users enter their own data
and/or FRED series, choose the specification and priors, and get impulse
responses, prior simulations and serial-correlation diagnostics.

Estimation runs the original MATLAB implementation, compiled to C with MATLAB Coder.
No MATLAB is needed to build or run the site.

## Layout

| Path | What |
|---|---|
| `linear-blp-matlab-code/` | Original MATLAB implementation (source of truth). Coder-related edits: `docs/MATLAB_CODER_CHANGES.md` |
| `matlab-codegen/` | Entry point for the web tool, code generation and test-fixture scripts (need MATLAB + MATLAB Coder) |
| `server/blp_c/generated/` | Generated C (committed; regenerate, don't edit) |
| `server/blp_api/` | Flask API: FRED proxy, data alignment, validation, streamed estimation runs |
| `server/tests/` | Unit tests and the MATLAB-vs-backend closeness tests, with MATLAB result fixtures |
| `blp-app/` | React 19 + Vite + MUI + Plotly frontend |
| `.github/workflows/` | CI, releases, Cloud Run and GitHub Pages deploys |
| `infra/gcp-setup.sh`, `docs/DEPLOYMENT.md` | Google Cloud setup and operations |

## Local development

Backend (Python 3.12+ and gcc, or MinGW on Windows):

```bash
cd server
python -m venv .venv && .venv/Scripts/pip install -r requirements-dev.txt   # .venv/bin/pip on Linux/macOS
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

1. Put the new files in `linear-blp-matlab-code/`. If anything fails to compile,
   see the rules in `docs/MATLAB_CODER_CHANGES.md`.
2. In MATLAB, from `matlab-codegen/`:
   ```matlab
   build_codegen('all')   % MEX for testing + C source into server/blp_c/generated
   check_reference()      % L0: run script vs entry point (expect 0 difference)
   export_fixtures()      % L1: MATLAB vs MEX for every case, writes the test fixtures
   ```
   If the run script's setup or post-processing changed, mirror it in
   `matlab-codegen/blp_webtool_entry.m` first.
3. Commit the MATLAB change, then the regenerated C and fixtures separately,
   e.g. `build(codegen): regenerate C and fixtures`.
4. CI fails if the C or the fixtures are older than the MATLAB sources
   (`scripts/source_hash.py`), and checks the backend against the new fixtures.

## Commits and releases

[Conventional Commits](https://www.conventionalcommits.org/), checked by commitlint
locally (husky) and in CI. Scopes: `matlab`, `codegen`, `c`, `api`, `data`, `ui`,
`tests`, `ci`, `deploy`, `docs`, `deps`, `release`.

Breaking changes get a `!` (`feat(api)!: ...`) and a line starting
`BREAKING CHANGE:` that says what breaks, both in the PR description and in each
`!` commit; the Commitlint check enforces it on PRs. Merges are squash or rebase
(no merge commits), so every commit on `main` is a conventional commit.

The API and the site are versioned separately. On every merge to `main`, CI runs,
then `scripts/release.sh` bumps the version of each part whose files changed,
updates its `CHANGELOG.md`, commits once to `main`, tags `api-v<version>` /
`web-v<version>` and starts a deploy that runs on that release commit. See
[docs/DEPLOYMENT.md](docs/DEPLOYMENT.md#releases).

## Citation

Javed, N. and Morley, J. (2026), "Diminishing Monetary Potency under Fiscal
Dominance: A Bayesian Local Projections Analysis", CAMA Working Paper.
