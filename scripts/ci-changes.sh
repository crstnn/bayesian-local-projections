#!/usr/bin/env bash
# Which CI jobs a change needs: prints api=true|false and web=true|false.
#
#   scripts/ci-changes.sh <base> <head>   a pull request: files changed in base...head
#   scripts/ci-changes.sh --release       a release commit: everything, since its run
#                                         may also deploy an earlier release's versions
#
# Paths match COMPONENTS in scripts/release.sh. A file outside both that CI or
# the build depends on (ci.yml, root npm files, the scripts CI runs, anything
# not listed below) runs everything; docs, repo tooling and files no CI job
# runs (the other workflows, the release and helper scripts) run neither.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

api=false web=false

if [[ "${1:-}" == "--release" ]]; then
  api=true web=true
else
  while IFS= read -r f; do
    case "$f" in
      server/* | matlab/* | codegen-tools/* | scripts/source_hash.py) api=true ;;
      blp-app/*) web=true ;;
      docs/* | infra/* | .husky/* | *.md | .gitignore | cliff.toml | commitlint.config.mjs) ;;
      scripts/make_icons.py | scripts/check_live.py | scripts/release.sh) ;;
      .github/workflows/commitlint.yml | .github/workflows/release.yml | .github/workflows/deploy*.yml) ;;
      *) api=true web=true ;;
    esac
  done < <(git diff --name-only "$1...$2")
fi

echo "api=$api"
echo "web=$web"
