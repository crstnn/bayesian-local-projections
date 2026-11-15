# Deployment

The site is static files on **GitHub Pages**. The API is a container on
**Google Cloud Run**. GitHub Actions releases and deploys both from `main`
(`.github/workflows/release.yml`, see [Releases](#releases)).

```
Browser --> GitHub Pages (blp-app)  --HTTPS-->  Cloud Run service "blp-api" (server/Dockerfile)
            static HTML/JS/CSS                  Flask + gunicorn, one process, 8 threads
                                                each estimation in its own child process
                                                (MATLAB Coder C library, progress as NDJSON)
                                                FRED_API_KEY from Secret Manager
```

## Going live (once)

You need: a Google account, a FRED API key
(<https://fred.stlouisfed.org/docs/api/api_key.html>) and admin rights on this
GitHub repository.

### 1. Google Cloud project and billing

1. In the [Google Cloud console](https://console.cloud.google.com), create a
   project (for example `blp-web-tool`) and note its **project ID**.
2. **Billing > Manage billing accounts > Create account**, then link it to the
   project. The budgets use the billing account's currency, so an Australian
   address gives AUD. Prefer an institutional account, so the service does not
   depend on one person's card.

### 2. Run the setup script

Open **Cloud Shell** (the `>_` icon in the console) and run:

```bash
git clone https://github.com/crstnn/bayesian-local-projections.git
cd bayesian-local-projections
PROJECT_ID=<project-id> GITHUB_REPO=crstnn/bayesian-local-projections bash infra/gcp-setup.sh
```

It prompts for the FRED key (stored only in Secret Manager) and creates:

* the APIs it needs, and an Artifact Registry repository `blp` that keeps the 2
  newest images;
* a deployer service account that GitHub Actions uses through Workload Identity
  Federation (no keys stored in GitHub; only this repository can use it), and a
  runtime service account for the service;
* the `fred-api-key` secret and the `<project-id>-blp-state` bucket for the
  usage totals;
* the Cloud Run spend cap and the project alert budget (see
  [Cost controls](#cost-controls-target-under-a7-a-month)).

It prints five values for the next step. Running it again is safe.

### 3. GitHub repository settings

* **Settings > Secrets and variables > Actions > Variables > New repository
  variable**, once for each printed value: `GCP_PROJECT_ID`, `GCP_REGION`,
  `GCP_WIF_PROVIDER`, `GCP_DEPLOY_SA`, `GCP_RUNTIME_SA`. They are identifiers,
  not secrets.
* **Settings > Pages > Build and deployment > Source: GitHub Actions.** Nothing
  else is needed: the workflow builds `blp-app` and publishes it. The site's
  address is `https://<owner>.github.io/bayesian-local-projections/`, which is
  what `VITE_BASE=/bayesian-local-projections/` in `blp-app/.env.production` is for.
* Optional: **Settings > Environments > production > Required reviewers** to
  approve each API deploy by hand. (`production` and `github-pages` appear there
  after their first deploy.)

### 4. First deploy

1. **Actions > Deploy > Run workflow**, with the latest api version (and the
   latest web version) shown under Releases. The run summary shows the service URL,
   `https://blp-api-<hash>.<region>.run.app`, and its health check.
2. Put that URL in `blp-app/.env.production` as `VITE_API_BASE_URL` and push it
   to `main` as `fix(deploy): point the site at the Cloud Run API`. That
   releases the next site version and publishes it to Pages. (The site deploy
   refuses to publish while the URL is the placeholder.)
3. Check: open the site and run the NZ example (Data step: paste
   `local-test/nz_quarterly.csv`); `<service URL>/api/health` shows
   `"env":"production"`, the version and the usage; both budgets appear under
   **Billing > Budgets & alerts**.

### Custom domain (optional)

1. **Settings > Pages > Custom domain**: enter it (e.g. `blp.example.org`), add the
   DNS record GitHub shows (a `CNAME` to `<owner>.github.io`), wait for the check,
   then tick **Enforce HTTPS**.
2. In `blp-app/.env.production` set `VITE_BASE=/`, and add the domain to
   `ALLOWED_ORIGINS` in `server/.env.production` (space-separated, origin only:
   `https://blp.example.org https://<owner>.github.io`). Push both; the API
   and the site release and redeploy.

## Releases

There are no release pull requests. `.github/workflows/release.yml` runs on every
push to `main`:

1. **CI** (the same jobs as on pull requests).
2. **Release** (`scripts/release.sh`). Each component looks only at the commits
   that touched its paths since its last tag:

   | Component | Paths | Version file | Changelog | Tag |
   |---|---|---|---|---|
   | API | `server/`, `linear-blp-matlab-code/`, `matlab-codegen/`, `scripts/source_hash.py` | `server/VERSION` | `server/CHANGELOG.md` | `api-v<version>` |
   | Site | `blp-app/` | `blp-app/package.json` | `blp-app/CHANGELOG.md` | `web-v<version>` |

   The MATLAB code counts as the API because a model change regenerates
   `server/blp_c`, which ships in the API image. The commit types decide the bump
   (`bump_level` in the script): breaking (`feat(api)!: ...` or a
   `BREAKING CHANGE:` footer) = major, `feat` = minor, `fix`/`perf` = patch,
   anything else (`docs`, `refactor`, `chore`, `ci`, `test`, ...) = no release.
   A dependency update that should ship is a `fix(deps): ...`. All bumped components go into **one** commit on
   `main`, `chore(release): api 0.2.0, web 0.1.1`, authored as the repository
   owner; then each gets a tag and a GitHub release. The push is atomic (commit
   and tags together) and pushes made by the workflow token start no new runs.
3. **Deploy** (`.github/workflows/deploy.yml`). The release job starts it on the
   release commit, so the deploy's result shows on the `chore(release)` commit,
   not on the change that triggered it. It deploys each released component from
   its tag, the API first. The API image is tagged with its version and
   `/api/health` reports it.

To preview the next release locally: `bash scripts/release.sh --dry-run`.
To redeploy or roll back: Actions > Deploy > Run workflow, with the released
versions (for example api `0.2.0`; leave web empty to skip it).

Changes outside every component's paths (root docs, workflows) release nothing.
If two merges land close together, the older run sees `main` has moved on and
leaves the release to the newer one.

## Configuration files

App settings live in env files, one per environment; change them with a normal
commit. Secrets never go in committed files.

| | Backend (`server/`) | Frontend (`blp-app/`) |
|---|---|---|
| Committed, per environment | `.env.development`, `.env.production` | `.env.development`, `.env.production` |
| Secrets / personal overrides (gitignored) | `.env` (any environment; never in the image) | `.env.local`, `.env.<mode>.local` (Vite's convention) |
| Every setting documented | `.env.example` | `.env.example` |
| Environment chosen by | `APP_ENV` (`development` default; the Docker image sets `production`) | Vite mode (`npm run dev` = development, `npm run build` = production) |

Precedence, highest first: real environment variables, then the gitignored
file(s), then the committed `.env.<env>`. On Cloud Run the deploy sets only
`APP_VERSION` and injects `FRED_API_KEY` from Secret Manager; everything else
comes from `server/.env.production`, baked into the image. Frontend values are
compiled into public JavaScript, so they must never contain secrets.

| To change | Edit |
|---|---|
| Sites allowed to call the API (CORS) | `server/.env.production` `ALLOWED_ORIGINS` |
| Concurrent runs, rate limit, run timeout | `server/.env.production` (`RUN_SLOTS`, `RUNS_PER_HOUR`, `MAX_RUN_SECONDS`) |
| Backend URL used by the site | `blp-app/.env.production` `VITE_API_BASE_URL` |
| Custom domain vs github.io path | `blp-app/.env.production` `VITE_BASE` |
| Google Analytics | `blp-app/.env.production` `VITE_GA_ID` |
| Production FRED key | Secret Manager: `gcloud secrets versions add fred-api-key --data-file=-` |
| Your local FRED key | `server/.env` (gitignored) |

## Cost controls (target: under A$7 a month)

Expected cost is **A$0**: the app keeps itself inside Cloud Run's free tier.
Three layers, each a backstop for the one before:

| Layer | What it does | Acts | Where |
|---|---|---|---|
| 1. Usage budget in the app | Counts estimation seconds for all users together; refuses new runs past **3 h/day** or **18 h/month** (UTC) with a clear message | Immediately | `server/.env.production` (`RUN_SECONDS_PER_DAY`, `RUN_SECONDS_PER_MONTH`) |
| 2. Cloud Run spend cap | Google pauses the service when this month's Cloud Run cost passes **A$6** | Within hours (Google: "not instantaneous") | Budget created by `infra/gcp-setup.sh` |
| 3. Project alert budget | Emails at 50/90/100% of **A$7** for everything in the project | After billing data arrives | Budget created by `infra/gcp-setup.sh` |

Why these numbers (us-central1, request-based billing; A$1 ≈ US$0.65):

* An instance (2 vCPU, 2 GiB) costs about US$0.19 (A$0.29) per hour, and only
  while it serves requests; it scales to zero when idle. `max-instances=1`, so
  at most one instance's worth is ever billed.
* The free tier is 180,000 vCPU-seconds and 360,000 GiB-seconds a month, i.e.
  25 instance-hours. Layer 1 stops at 18 h of estimations, leaving room for
  start-up, health checks and FRED lookups. Two runs at once are both counted
  in full, so the count is conservative.
* The usage totals live in a Cloud Storage bucket mounted at `/state`, so
  restarts and scale-to-zero don't reset them. If the mount fails the app logs
  a warning and counts in memory instead (layer 2 still applies). After the
  first deploy, check that `usage` in `/api/health` survives a redeploy.
* The spend cap uses list prices before credits. If Google counts free-tier
  usage towards it, it trips earlier than A$6 of real spend: still safe.
  Overshoot from its lag is small because layer 1 has normally stopped runs first.
* Everything else stays in free tiers: Artifact Registry keeps 2 images (under
  0.5 GB), Secret Manager (one secret, read at start-up), the state bucket (one
  tiny file), GitHub Pages and Actions (public repo).

When a cap is hit: layer 1 lifts by itself at the next UTC day/month. Layer 2
lifts on the 1st, or by hand: Billing > Budgets & alerts > the spend cap >
*Lift spend cap* (services can take up to an hour to recover). To allow more use,
raise `RUN_SECONDS_PER_MONTH` and, if needed, the cap (`SPEND_CAP`), keeping
the cost of the extra hours (about A$0.29 each) under the limit you want.

Other request limits: 2 estimations at once (`RUN_SLOTS`), 840 s per run
(`MAX_RUN_SECONDS`, under the 900 s Cloud Run timeout), 30 runs per IP per hour
(`RUNS_PER_HOUR`).

## Security

What a visitor can send, and why it cannot run anything on the server:

* **Three endpoints only:** `GET /api/health`, `GET /api/fred/observations`
  (series ID checked against `[A-Z0-9_.]`, frequency `q` or `m`; the request to
  FRED goes to a fixed URL) and `POST /api/run` (JSON, at most 5 MB).
* **Runs take numbers, not code.** `/api/run` accepts finite numbers, a few
  whitelisted options and short labels. Everything is validated and bounded
  (1 to 5 responses, up to 5 controls, at most 2,000 observations, horizon and
  lags within limits) before the compiled estimation code sees it. Nothing
  from a request is evaluated, executed, passed to a shell or used as a path.
* **Isolation.** Each estimation runs in its own process, so state from one run
  never reaches another, and a crash ends only that run. The container runs as
  a non-root user, inside Cloud Run's sandbox, with one runtime service account
  that can read only the FRED key and the usage bucket.
* **Abuse limits.** 30 runs per caller per hour (keyed on the address Google's
  front end records, which callers cannot forge), 2 runs at once, 14 minutes per
  run, the usage budget and the spend cap. Failed runs return a generic message;
  details go only to the server log.
* **Secrets.** The FRED key is only in Secret Manager (production) and the
  gitignored `server/.env` (local). GitHub holds no keys: deploys use Workload
  Identity Federation, accepted only from this repository's `main` branch.
* **Workflows.** Pull requests from forks get no secrets (`pull_request`, not
  `pull_request_target`); inputs reach shell commands only through environment
  variables, and deploy versions must match `1.2.3`.
* **Browser.** Data stays in the visitor's tab until they run an estimation;
  React escapes all text, and the site sets no cookies unless Google Analytics
  (`VITE_GA_ID`) is turned on.

## Operations

* **Logs:** Cloud console > Cloud Run > blp-api > Logs.
* **Rollback:** Cloud Run > Revisions > route traffic to a previous revision.
* **Deploys and running estimations:** a new revision takes new requests while
  the old one finishes the requests it is serving. If a stream breaks anyway,
  the browser resubmits the same request, and the fixed seed gives the same result.
* **FRED key rotation:** `gcloud secrets versions add fred-api-key --data-file=-`
  then redeploy (or wait for the next deploy).
