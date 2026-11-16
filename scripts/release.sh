#!/usr/bin/env bash
# Release every component that changed since its last tag, straight from main:
# bump its version file, prepend its CHANGELOG.md, make ONE release commit for
# all components, tag each (<component>-v<version>), push, and publish a GitHub
# release per tag. Run by .github/workflows/release.yml after CI passes.
#
#   scripts/release.sh --dry-run   show what would be released (safe locally)
#
# Each component sees only commits that touched its paths. The MATLAB sources
# belong to the API: a model change regenerates server/blp_c, which ships in
# the API image. Commits like docs/ci/chore that touch no component's paths
# never release anything.
set -euo pipefail

DRY_RUN=false
[[ "${1:-}" == "--dry-run" ]] && DRY_RUN=true
cd "$(git rev-parse --show-toplevel)"
export NO_COLOR=1

# name | version file | paths (space-separated)
COMPONENTS=(
  "api|server/VERSION|server linear-blp-matlab-code matlab-codegen scripts/source_hash.py"
  "web|blp-app/package.json|blp-app"
)

cliff() { npx --no -- git-cliff "$@" 2>/dev/null; }

read_version() {  # <file>
  case "$1" in
    *.json) node -p "require('./$1').version" ;;
    *)      tr -d '[:space:]' < "$1" ;;
  esac
}

write_version() {  # <file> <version>
  case "$1" in
    */package.json) npm version "$2" --no-git-tag-version --allow-same-version \
                      --prefix "$(dirname "$1")" > /dev/null ;;
    *)              printf '%s\n' "$2" > "$1" ;;
  esac
}

# Decide how far to bump from the conventional commit messages on stdin (full
# messages, each terminated by a NUL byte). Print one of: major minor patch none
#   breaking ("type!:" or a "BREAKING CHANGE:" footer) -> major
#   feat -> minor;  fix, perf -> patch;  anything else -> none
# (dependency updates that should ship: "fix(deps): ...")
bump_level() {
  local level=0 msg subject  # 0 none, 1 patch, 2 minor, 3 major
  while IFS= read -r -d '' msg; do
    msg="${msg#$'\n'}"  # git log puts a newline before every commit after the first
    subject="${msg%%$'\n'*}"
    if [[ "$subject" =~ ^[a-z]+(\([^\)]*\))?!: ]] || grep -qE '^BREAKING[ -]CHANGE:' <<< "$msg"; then
      level=3; break
    elif [[ "$subject" =~ ^feat(\([^\)]*\))?: ]]; then
      (( level < 2 )) && level=2
    elif [[ "$subject" =~ ^(fix|perf)(\([^\)]*\))?: ]]; then
      (( level < 1 )) && level=1
    fi
  done
  local names=(none patch minor major)
  echo "${names[$level]}"
}

next_version() {  # <version> <major|minor|patch>
  local major minor patch
  IFS=. read -r major minor patch <<< "$1"
  case "$2" in
    major) echo "$((major + 1)).0.0" ;;
    minor) echo "$major.$((minor + 1)).0" ;;
    patch) echo "$major.$minor.$((patch + 1))" ;;
  esac
}

if ! $DRY_RUN; then
  git fetch --quiet --tags origin main
  if [[ "$(git rev-parse HEAD)" != "$(git rev-parse origin/main)" ]]; then
    echo "main has moved on since this run started; the newer run will release it."
    exit 0
  fi
fi

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

released=() tags=() summary=()
for entry in "${COMPONENTS[@]}"; do
  IFS='|' read -r name file paths <<< "$entry"
  read -ra pathspec <<< "$paths"
  include=(); for p in "${pathspec[@]}"; do include+=(--include-path "$p" --include-path "$p/**"); done

  last_tag="$(git tag --list "$name-v*" --sort=-v:refname --merged HEAD | head -n1)"
  current="$(read_version "$file")"
  if [[ -z "$last_tag" ]]; then
    version="$current"  # first release: ship the version already in the file
    echo "$name: first release, $version"
  else
    git log --format='%B%x00' "$last_tag..HEAD" -- "${pathspec[@]}" > "$work/commits"
    level="$(bump_level < "$work/commits")"
    if [[ "$level" == none ]]; then
      echo "$name: nothing to release since $last_tag"
      continue
    fi
    version="$(next_version "${last_tag#"$name"-v}" "$level")"
    echo "$name: $level bump, ${last_tag#"$name"-v} -> $version"
  fi

  tag="$name-v$version"
  notes="$(cliff "${include[@]}" --tag-pattern "^$name-v" --unreleased --tag "$tag" --strip all)"
  if $DRY_RUN; then
    printf '%s\n\n' "$notes"
    continue
  fi

  write_version "$file" "$version"
  changelog="$(dirname "$file")/CHANGELOG.md"
  { echo "# Changelog"; echo; echo "$notes"
    [[ -f "$changelog" ]] && tail -n +2 "$changelog"; } > "$changelog.new"
  mv "$changelog.new" "$changelog"
  git add "$file" "$changelog"
  [[ "$file" == */package.json ]] && git add "$(dirname "$file")/package-lock.json"

  released+=("$name=$version") tags+=("$tag") summary+=("$name $version")
  printf '%s\n' "$notes" > "$work/$tag.md"
done

$DRY_RUN && exit 0
if [[ ${#tags[@]} -eq 0 ]]; then
  echo "Nothing to release."
  exit 0
fi

subject="chore(release): $(IFS=,; echo "${summary[*]}" | sed 's/,/, /g')"
# [skip ci]: the push of this commit must not start the Release workflow again
# (CI already passed on the commit before it; the workflow starts Deploy itself)
git commit --quiet -m "$subject" -m "[skip ci]"
for tag in "${tags[@]}"; do git tag "$tag"; done
# Atomic: the commit and every tag land together, or nothing does.
git push --atomic origin HEAD:main "${tags[@]}"

for tag in "${tags[@]}"; do
  gh release create "$tag" --title "${tag/-v/ }" --notes-file "$work/$tag.md" --verify-tag
done

# Workflow outputs: api=<version>, web=<version> for each released component
if [[ -n "${GITHUB_OUTPUT:-}" ]]; then
  printf '%s\n' "${released[@]}" >> "$GITHUB_OUTPUT"
fi
echo "$subject"
