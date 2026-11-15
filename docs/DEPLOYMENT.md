# Deployment

The frontend is a static site on **GitHub Pages**. The backend is a container on
**Google Cloud Run**. Both deploy from GitHub Actions on pushes to `main`
(`.github/workflows/deploy-frontend.yml`, `deploy-backend.yml`) after CI passes.

```
GitHub Pages (blp-app)  --HTTPS-->  Cloud Run service "blp-api" (server/Dockerfile)
                                       Flask + gunicorn, one process, 8 threads
                                       each estimation runs in its own child process
                                       (MATLAB Coder C library, progress streamed as NDJSON)
                                       FRED_API_KEY from Secret Manager
```

## 1. Google Cloud project (once)

1. Create a project and attach a billing account (the professor's or the
   university's, so the service does not depend on one person).
2. Run the setup script in Cloud Shell (it prompts for the FRED API key):

   ```bash
   PROJECT_ID=<project-id> GITHUB_REPO=crstnn/bayesian-local-projections bash infra/gcp-setup.sh
   ```

   It enables the APIs, creates an Artifact Registry repository that keeps the
   five newest images, a deployer service account that GitHub Actions uses through
   Workload Identity Federation (no keys stored in GitHub), a runtime service
   account, and the `fred-api-key` secret. It prints the GitHub variables for step 2.

## 2. GitHub repository settings (once)

**Settings > Secrets and variables > Actions > Variables** (infrastructure only):
`GCP_PROJECT_ID`, `GCP_REGION`, `GCP_WIF_PROVIDER`, `GCP_DEPLOY_SA`, `GCP_RUNTIME_SA`,
all printed by the setup script.
The script also creates the state bucket and both budgets (step 3).

**Settings > Pages**: Source = GitHub Actions; set the custom domain there (with a
DNS CNAME record to `<owner>.github.io`) and enforce HTTPS.

**Settings > Environments > production**: optionally require a reviewer before
backend deploys.

Deploy order the first time: the first merge to `main` releases `api-v0.1.0` and
`web-v0.1.0`. The API deploys; the site deploy fails on purpose while
`VITE_API_BASE_URL` in `blp-app/.env.production` is still the placeholder. Put the
Cloud Run URL there in a `fix(deploy): ...` commit and merge it: that releases and
deploys the next site version.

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
3. **Deploy** each released component from its tag, the API first. The API image
   is tagged with its version and `/api/health` reports it.

To preview the next release locally: `bash scripts/release.sh --dry-run`.
To redeploy or roll back: Actions > Deploy backend / Deploy frontend > Run
workflow, with a released version (for example `0.2.0`).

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

## 3. Cost controls (target: under A$7 a month)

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

## 4. Operations

* **Logs:** Cloud console > Cloud Run > blp-api > Logs.
* **Rollback:** Cloud Run > Revisions > route traffic to a previous revision.
* **Deploys and running estimations:** a new revision takes new requests while
  the old one finishes the requests it is serving. If a stream breaks anyway,
  the browser resubmits the same request, and the fixed seed gives the same result.
* **FRED key rotation:** `gcloud secrets versions add fred-api-key --data-file=-`
  then redeploy (or wait for the next deploy).
