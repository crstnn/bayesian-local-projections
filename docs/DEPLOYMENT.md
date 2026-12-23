# Deployment

The site is static files on **GitHub Pages**. The API is a container on
**Google Cloud Run**. GitHub Actions releases and deploys both from `main`
(`.github/workflows/release.yml`, see [Releases](#releases)).

```
Browser --> GitHub Pages (blp-app)  --HTTPS-->  Cloud Run service "blp-api" (server/Dockerfile)
            static HTML/JS/CSS                  Flask app, gunicorn ASGI worker, HTTP/2
                                                one estimation at a time per instance
                                                (RUN_SLOTS), others queued in order;
                                                each in its own child process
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

The script needs no other file, so uploading `infra/gcp-setup.sh` (Cloud
Shell's **⋮ > Upload**) and running `PROJECT_ID=... GITHUB_REPO=... bash gcp-setup.sh`
works too.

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
  not secrets. Optional: `CLOUD_RUN_MAX_INSTANCES` (default 12) and
  `CLOUD_RUN_CONCURRENCY` (default 2), see [Scaling and busy periods](#scaling-and-busy-periods).
* **Settings > Pages > Build and deployment > Source: GitHub Actions.** Nothing
  else is needed: the workflow builds `blp-app` and publishes it. The site's
  address is `https://<owner>.github.io/bayesian-local-projections/`, which needs
  `VITE_BASE=/bayesian-local-projections/` in `blp-app/.env.production`; with a
  custom domain (as now) it is `VITE_BASE=/`.
* Optional: **Settings > Environments > production > Required reviewers** to
  approve each API deploy by hand. (`production` and `github-pages` appear there
  after their first deploy.)

### 4. First deploy

1. **Actions > Deploy > Run workflow**, with the latest api version shown under
   Releases (for example `0.4.1`) and web left empty: the site deploys in the
   next step. The run summary shows the service URL,
   `https://blp-api-<hash>.<region>.run.app`, and its health check.
2. Put that URL in `blp-app/.env.production` as `VITE_API_BASE_URL` and push it
   to `main` as `fix(deploy): point the site at the Cloud Run API`. That
   releases the next site version and publishes it to Pages. (The site deploy
   refuses to publish while the URL is the placeholder.)
3. Check: open the site and run the NZ example (Data step: **Load the NZ linear example**);
   `<service URL>/api/health` shows `"env":"production"`, the version, the usage
   and the run queue; both budgets appear under **Billing > Budgets & alerts**.
4. Check what only the live service can show (uses one short run):
   ```bash
   npm run check-live -- <service URL>
   ```
   It starts an estimation over HTTP/2 and checks that quick requests still get
   through while it runs. It then resets the run's stream, as a closed browser
   tab does: confirm in **Cloud Run > blp-api > Logs** that a line saying the run
   "stopped after ... nobody is waiting for it" appears within a few seconds.

### Custom domain (optional)

1. At the DNS host, add the record: a `CNAME` to `<owner>.github.io` for a
   subdomain (e.g. `blp.example.org`), or four `A` records for GitHub Pages'
   addresses on the bare domain (see GitHub's Pages documentation).
2. **Settings > Pages > Custom domain**: enter the domain, wait for the check,
   then tick **Enforce HTTPS**.
3. In `blp-app/.env.production` set `VITE_BASE=/` and `VITE_SITE_URL` to the
   new address (with a trailing slash), and add the domain to `ALLOWED_ORIGINS`
   in `server/.env.production` (space-separated, origin only:
   `https://blp.example.org https://<owner>.github.io`). Push both; the API
   and the site release and redeploy. Do this after step 2 has worked: until
   then the site is still served from `/<repo>/`.

The live site uses `https://bayesianlocalprojections.com`. Further apps can use
their own subdomains of it (a `CNAME` each, one repository per Pages site).

## Releases

There are no release pull requests. `.github/workflows/release.yml` runs on every
push to `main`, which is either a merged pull request (whose checks have passed)
or the release commit that follows it:

1. **Release**, on a merged pull request (`scripts/release.sh`). Each component
   looks only at the commits that touched its paths since its last tag:

   | Component | Paths | Version file | Changelog | Tag |
   |---|---|---|---|---|
   | API | `server/`, `matlab/`, `codegen-tools/`, `scripts/source_hash.py`, `.github/workflows/deploy-backend.yml` (scaling settings) | `server/VERSION` | `server/CHANGELOG.md` | `api-v<version>` |
   | Site | `blp-app/` | `blp-app/package.json` | `blp-app/CHANGELOG.md` | `web-v<version>` |

   The MATLAB code counts as the API because a model change regenerates
   `server/blp_c`, which ships in the API image. The commit types decide the bump
   (`bump_level` in the script): breaking (`feat(api)!: ...` or a
   `BREAKING CHANGE:` footer) = major, `feat` = minor, `fix`/`perf`/`refactor`/`build`
   = patch, anything else (`docs`, `chore`, `ci`, `test`, ...) = no release.
   `refactor` and `build` release because they can change what runs (a
   regenerated C library, a dependency update). All bumped components go into **one** commit on
   `main`, `chore(release): api 0.2.0, web 0.1.1`, made by the GitHub Actions
   bot; then each gets a tag and a GitHub release. The push is atomic (commit
   and tags together) and uses the deploy key `RELEASE_DEPLOY_KEY`, the only
   thing allowed to push to `main` directly. A merge that releases nothing
   (docs, CI, tests) stops here.
2. **CI on the release commit.** Pushing the release commit runs the workflow
   again; this time it skips the release step and runs all of CI on the release
   commit itself, exactly as it will be deployed.
3. **Deploy** (`.github/workflows/deploy.yml`), once CI has passed, with the
   latest version of each component in the release commit that is not live yet
   (the API's `/api/health` and the site's `version.txt` say what is live), so
   the deploy's result shows on the `chore(release)` commit. A release whose own
   run was replaced in the queue by a later release commit is deployed by that
   later run. It deploys each component from its tag, the API first. The API image is tagged with its version and `/api/health`
   reports it. If CI fails on a release commit, nothing is deployed; the fix is a
   new pull request, which makes the next version.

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
| Google Analytics (measurement ID) | `blp-app/.env.production` `VITE_GOOGLE_TAG_ID` |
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
  while it serves requests; it scales to zero when idle. Each instance runs one
  estimation at a time, so billed instance time is the estimation time.
  **The number of instances doesn't change the cost of a given amount of
  work**: two instances doing one run each bill the same as one instance doing
  them one after the other. More instances only let it happen at the same time.
* The free tier is 180,000 vCPU-seconds and 360,000 GiB-seconds a month, i.e.
  25 instance-hours. Layer 1 stops at 18 h of estimations, leaving room for
  start-up, health checks and FRED lookups.
* Layer 1 counts all instances together: each instance writes its own file in
  the Cloud Storage bucket mounted at `/state`, and the check adds them up
  (instances never write the same file; Cloud Storage has no locking). Restarts
  and scale-to-zero don't reset it. It can overshoot by about one run per
  instance, since runs in progress elsewhere are counted when they finish. If
  the mount fails the app logs a warning and counts in memory (layer 2 still
  applies). After the first deploy, check that `usage` in `/api/health`
  survives a redeploy.
* With more instances, a busy period uses the day's 3 hours faster: at 12
  instances running flat out, in about 15 minutes. The monthly ceiling is
  unchanged.
* The spend cap uses list prices before credits. If Google counts free-tier
  usage towards it, it trips earlier than A$6 of real spend: still safe.
  Overshoot from its lag is small because layer 1 has normally stopped runs first.
* Everything else stays in free tiers: Artifact Registry keeps 2 images (under
  0.5 GB), Secret Manager (one secret, read at start-up), the state bucket
  (usage files and cached results, which a lifecycle rule deletes after 30 days),
  GitHub Pages and Actions.

When a cap is hit: layer 1 lifts by itself at the next UTC day/month. Layer 2
lifts on the 1st, or by hand: Billing > Budgets & alerts > the spend cap >
*Lift spend cap* (services can take up to an hour to recover). To allow more use,
raise `RUN_SECONDS_PER_MONTH` and, if needed, the cap (`SPEND_CAP`), keeping
the cost of the extra hours (about A$0.29 each) under the limit you want.

Other request limits: one estimation at a time per instance (`RUN_SLOTS`), 540 s
per run (`MAX_RUN_SECONDS`), at most 300 s in the queue (`QUEUE_WAIT_SECONDS`;
queue plus run stay inside Cloud Run's 900 s timeout), 100 runs per IP per hour
(`RUNS_PER_HOUR`, counted per instance).

## Scaling and busy periods

How a request for an estimation is handled:

1. **Cloud Run's load balancer** picks an instance with room. Each takes up to
   `CLOUD_RUN_CONCURRENCY` requests (default 2: the run and one more, either
   waiting its turn or a quick one such as a FRED lookup). When all are full it
   starts another, up to `CLOUD_RUN_MAX_INSTANCES` (default 12). Beyond that a request waits about 10 s
   at Google's side and is then refused (429); the site waits and retries a few
   times (5, 15, 30, 60 s) before saying the server is busy.
2. **On the instance**, runs go first come, first served through one run slot.
   Waiting users see their place and an estimated wait, which is updated from
   the progress of the runs in front. A request that would wait more than
   `QUEUE_WAIT_SECONDS` is told so at once.
3. **Identical requests share one run** (e.g. a class all running the example):
   the second request joins the first, and finished results are kept in the
   bucket (`RESULTS_DIR`), so every instance can answer a repeat at once.
4. **Leaving stops the run**: when nobody is waiting for a run any more (tabs
   closed), it leaves the queue or is stopped, freeing the slot.

Why it's set up this way (all from Cloud Run's documented behaviour):

* **One run per 2 vCPU (`RUN_SLOTS=1`, `--cpu=2`).** Cloud Run's *adaptive
  concurrency tuning* lowers an instance's concurrency by 1 every second its CPU
  is over 90%, and can't be turned off. An estimation keeps one core fully busy,
  so two runs on 2 vCPU would stop the instance taking new requests, including
  quick ones, until a run ends. One run keeps it near 50%.
* **HTTP/2 end to end (`--use-http2`).** Over HTTP/1.1, Cloud Run doesn't tell
  the container that a browser went away, so an abandoned run would hold its
  slot to the end. Gunicorn's ASGI worker serves each HTTP/2 stream as its own
  task (its threaded worker serves one connection's streams one after another,
  which would let one run block other requests), and `blp_api/asgi.py` stops
  reading a response as soon as its stream is reset. CI checks this end to end
  on Linux (`server/tests/test_http2.py`); `scripts/check_live.py` checks it
  through Cloud Run.
* **Shared state only in the bucket.** Queues and run sharing are per instance;
  results and the usage budget are shared, so adding instances needs no other
  change. The per-IP limit is per instance (Cloud Run's session affinity uses a
  cookie, which browsers block from `github.io` to `run.app`).
* Cloud Run can briefly run more instances than `max-instances` (it says "a
  few times per week", for up to 15 minutes); layer 1 still bounds the cost.

To handle more at once, raise `CLOUD_RUN_MAX_INSTANCES` (a repository variable;
takes effect on the next deploy). Lower `CLOUD_RUN_CONCURRENCY` to start new
instances sooner instead of queueing. If use grows far beyond this, the next
step is a separate service for estimations behind a task queue, with this
scheduler in front.

## Security

What a visitor can send, and why it cannot run anything on the server:

* **Three endpoints only:** `GET /api/health`, `GET /api/fred/observations`
  (series ID checked against `[A-Z0-9_.]`, frequency `q` or `m`; the request to
  FRED goes to a fixed URL) and `POST /api/run` (JSON, at most 5 MB).
* **Runs take numbers, not code.** `/api/run` accepts finite numbers, a few
  whitelisted options and short labels. Everything is validated and bounded
  (1 to 4 responses, up to 5 controls, at most 2,000 observations, horizon and
  lags within limits; for the state-dependent model also the threshold
  settings, and at most 768 MB of working memory for its threshold sampler)
  before the compiled estimation code sees it. Nothing from a request is
  evaluated, executed, passed to a shell or used as a path.
* **Isolation.** Each estimation runs in its own process, so state from one run
  never reaches another, and a crash ends only that run. The container runs as
  a non-root user, inside Cloud Run's sandbox, with one runtime service account
  that can read only the FRED key and the usage bucket.
* **Abuse limits.** 100 runs per caller per hour (keyed on the address Google's
  front end records, which callers cannot forge), one run at a time per
  instance and at most 12 instances, 9 minutes per run (`MAX_RUN_SECONDS`; a run
  whose pace shows it would take more than twice that is stopped early), the usage budget and the spend cap. Failed runs return a generic message;
  details go only to the server log.
* **Secrets.** The FRED key is only in Secret Manager (production) and the
  gitignored `server/.env` (local). GitHub holds no Google keys: deploys use
  Workload Identity Federation, accepted only from this repository's `main`
  branch. Its one secret is `RELEASE_DEPLOY_KEY`, a deploy key that can push to
  this repository only (see [Releases](#releases)).
* **`main` takes pull requests only** (repository ruleset "main: pull requests
  only"): the six CI and Commitlint checks must pass, history stays linear (rebase
  or squash merges), and force-pushes and deletion are blocked. Only the release
  deploy key pushes directly; an admin can merge a pull request without its
  checks in an emergency, but cannot push to `main`.
* **Workflows.** Pull requests from forks get no secrets (`pull_request`, not
  `pull_request_target`); inputs reach shell commands only through environment
  variables, and deploy versions must match `1.2.3`.
* **Browser.** Data stays in the visitor's tab until they run an estimation;
  React escapes all text, and the site sets no cookies unless Google Analytics
  (`VITE_GOOGLE_TAG_ID`) is turned on.

## Operations

* **Logs:** Cloud console > Cloud Run > blp-api > Logs.
* **Rollback:** Cloud Run > Revisions > route traffic to a previous revision.
* **Deploys and running estimations:** a new revision takes new requests while
  the old one finishes the requests it is serving. If a stream breaks anyway,
  the browser resubmits the same request, and the fixed seed gives the same result.
* **FRED key rotation:** `gcloud secrets versions add fred-api-key --data-file=-`
  then redeploy (or wait for the next deploy).
