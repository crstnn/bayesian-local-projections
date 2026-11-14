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

**Settings > Secrets and variables > Actions > Variables**

| Variable | Value |
|---|---|
| `GCP_PROJECT_ID`, `GCP_REGION`, `GCP_WIF_PROVIDER`, `GCP_DEPLOY_SA`, `GCP_RUNTIME_SA` | printed by the setup script |
| `ALLOWED_ORIGINS` | site origins allowed to call the API, space-separated, e.g. `https://blp.example.org https://crstnn.github.io` |
| `API_BASE_URL` | the Cloud Run service URL (shown in the first backend deploy's summary) |
| `VITE_BASE` | `/` for a custom domain, `/bayesian-local-projections/` for the github.io address |
| `GA_ID` | optional Google Analytics 4 measurement ID |

**Settings > Pages**: Source = GitHub Actions; set the custom domain there (with a
DNS CNAME record to `<owner>.github.io`) and enforce HTTPS.

**Settings > Environments > production**: optionally require a reviewer before
backend deploys.

Deploy order the first time: run the backend workflow (Actions > Deploy backend >
Run workflow), copy its URL into `API_BASE_URL`, then run the frontend workflow.

## 3. Cost controls

The service settings put a ceiling on the worst case, and a spend cap stops it entirely.

| Control | Setting | Where |
|---|---|---|
| Max instances | 2 | `deploy-backend.yml` |
| CPU / memory per instance | 2 vCPU, 2 GiB | `deploy-backend.yml` |
| Concurrent estimations per instance | 2 (`RUN_SLOTS`) | `deploy-backend.yml` |
| Request timeout | 900 s (estimation stopped at 840 s) | `deploy-backend.yml` |
| Runs per client IP per hour | 30 (`RUNS_PER_HOUR`) | `deploy-backend.yml` |
| Scale to zero | `min-instances=0` | `deploy-backend.yml` |
| **Spend cap** | e.g. US$20/month on Cloud Run | Cloud console |

**Spend cap (console):** Billing > Budgets & alerts > Create budget. Scope it to the
project and the **Cloud Run** service, set the amount, keep the email alerts
(50/90/100%), and turn on the spend cap enforcement. When the cap is reached,
new requests are refused until the next month or until the cap is raised;
requests already running finish. Enforcement is not instantaneous, so the
instance and timeout limits above bound any overshoot.

Typical academic use should stay within Cloud Run's free tier: CPU is billed
only while a request is being processed, and the service scales to zero.

## 4. Operations

* **Logs:** Cloud console > Cloud Run > blp-api > Logs.
* **Rollback:** Cloud Run > Revisions > route traffic to a previous revision.
* **Deploys and running estimations:** a new revision takes new requests while
  the old one finishes the requests it is serving. If a stream breaks anyway,
  the browser resubmits the same request, and the fixed seed gives the same result.
* **FRED key rotation:** `gcloud secrets versions add fred-api-key --data-file=-`
  then redeploy (or wait for the next deploy).
