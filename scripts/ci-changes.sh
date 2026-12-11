#!/usr/bin/env bash
# Which CI jobs a change needs: prints api=true|false and web=true|false.
#
#   scripts/ci-changes.sh <base> <head>   a pull request: files changed in base...head
#   scripts/ci-changes.sh --release       a release commit: the api-v/web-v tags on HEAD
#
# Paths match COMPONENTS in scripts/release.sh. A file outside both that CI or
# the build depends on (workflows, root npm files, the other scripts, anything
# not listed below) runs everything; docs and repo tooling run neither.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

api=false web=false

if [[ "${1:-}" == "--release" ]]; then
  git tag --points-at HEAD | grep -q '^api-v' && api=true
  git tag --points-at HEAD | grep -q '^web-v' && web=true
  # A release commit always has a tag; if not, test everything.
  [[ $api == false && $web == false ]] && api=true web=true
else
  while IFS= read -r f; do
    case "$f" in
      server/* | matlab/* | codegen-tools/* | scripts/source_hash.py) api=true ;;
      blp-app/*) web=true ;;
      docs/* | infra/* | .husky/* | *.md | .gitignore | cliff.toml | commitlint.config.mjs) ;;
      *) api=true web=true ;;
    esac
  done < <(git diff --name-only "$1...$2")
fi

echo "api=$api"
echo "web=$web"
