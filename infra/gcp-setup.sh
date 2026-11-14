#!/usr/bin/env bash
# One-time Google Cloud setup for the BLP backend (see docs/DEPLOYMENT.md).
# Run in Cloud Shell, or anywhere gcloud is logged in as a project owner:
#
#   PROJECT_ID=my-blp-project GITHUB_REPO=crstnn/bayesian-local-projections bash infra/gcp-setup.sh
#
# Creates: an Artifact Registry repository (keeps the 5 newest images), a
# deployer service account used by GitHub Actions through Workload Identity
# Federation (no keys), a runtime service account for the service, and the
# FRED API key secret. Prints the GitHub repository variables to set.
set -euo pipefail

PROJECT_ID="${PROJECT_ID:?set PROJECT_ID}"
GITHUB_REPO="${GITHUB_REPO:?set GITHUB_REPO (owner/name)}"
REGION="${REGION:-us-central1}"   # a Tier 1 Cloud Run region (lowest prices)

gcloud config set project "$PROJECT_ID"
PROJECT_NUMBER="$(gcloud projects describe "$PROJECT_ID" --format='value(projectNumber)')"

gcloud services enable run.googleapis.com artifactregistry.googleapis.com \
  iamcredentials.googleapis.com secretmanager.googleapis.com sts.googleapis.com

# Container images
gcloud artifacts repositories describe blp --location="$REGION" >/dev/null 2>&1 || \
  gcloud artifacts repositories create blp --repository-format=docker --location="$REGION" \
    --description="BLP web tool backend images"
cat > /tmp/blp-cleanup.json <<'EOF'
[
  {"name": "keep-newest-5", "action": {"type": "Keep"}, "mostRecentVersions": {"keepCount": 5}},
  {"name": "delete-rest", "action": {"type": "Delete"}, "condition": {"tagState": "ANY"}}
]
EOF
gcloud artifacts repositories set-cleanup-policies blp --location="$REGION" \
  --policy=/tmp/blp-cleanup.json --no-dry-run

# Service accounts
DEPLOY_SA="blp-deployer@${PROJECT_ID}.iam.gserviceaccount.com"
RUNTIME_SA="blp-runtime@${PROJECT_ID}.iam.gserviceaccount.com"
gcloud iam service-accounts describe "$DEPLOY_SA" >/dev/null 2>&1 || \
  gcloud iam service-accounts create blp-deployer --display-name="BLP deploy (GitHub Actions)"
gcloud iam service-accounts describe "$RUNTIME_SA" >/dev/null 2>&1 || \
  gcloud iam service-accounts create blp-runtime --display-name="BLP Cloud Run runtime"

for role in roles/run.admin roles/artifactregistry.writer; do
  gcloud projects add-iam-policy-binding "$PROJECT_ID" --member="serviceAccount:${DEPLOY_SA}" \
    --role="$role" --condition=None >/dev/null
done
gcloud iam service-accounts add-iam-policy-binding "$RUNTIME_SA" \
  --member="serviceAccount:${DEPLOY_SA}" --role=roles/iam.serviceAccountUser >/dev/null

# FRED API key (prompted; never stored in the repository)
if ! gcloud secrets describe fred-api-key >/dev/null 2>&1; then
  read -r -s -p "FRED API key: " FRED_KEY; echo
  printf '%s' "$FRED_KEY" | gcloud secrets create fred-api-key --data-file=- --replication-policy=automatic
fi
gcloud secrets add-iam-policy-binding fred-api-key --member="serviceAccount:${RUNTIME_SA}" \
  --role=roles/secretmanager.secretAccessor >/dev/null

# Workload Identity Federation: only this GitHub repository may deploy
gcloud iam workload-identity-pools describe github --location=global >/dev/null 2>&1 || \
  gcloud iam workload-identity-pools create github --location=global --display-name="GitHub Actions"
gcloud iam workload-identity-pools providers describe github --location=global \
  --workload-identity-pool=github >/dev/null 2>&1 || \
  gcloud iam workload-identity-pools providers create-oidc github --location=global \
    --workload-identity-pool=github --issuer-uri="https://token.actions.githubusercontent.com" \
    --attribute-mapping="google.subject=assertion.sub,attribute.repository=assertion.repository" \
    --attribute-condition="assertion.repository=='${GITHUB_REPO}'"
gcloud iam service-accounts add-iam-policy-binding "$DEPLOY_SA" --role=roles/iam.workloadIdentityUser \
  --member="principalSet://iam.googleapis.com/projects/${PROJECT_NUMBER}/locations/global/workloadIdentityPools/github/attribute.repository/${GITHUB_REPO}" >/dev/null

cat <<EOF

Done. Set these GitHub repository variables (Settings > Secrets and variables > Actions > Variables):
  GCP_PROJECT_ID   = ${PROJECT_ID}
  GCP_REGION       = ${REGION}
  GCP_WIF_PROVIDER = projects/${PROJECT_NUMBER}/locations/global/workloadIdentityPools/github/providers/github
  GCP_DEPLOY_SA    = ${DEPLOY_SA}
  GCP_RUNTIME_SA   = ${RUNTIME_SA}
  ALLOWED_ORIGINS  = https://<your-domain> https://<owner>.github.io   (space-separated)
Then add the spend cap in the console (docs/DEPLOYMENT.md, step 3).
EOF
