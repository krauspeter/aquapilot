#!/usr/bin/env bash
# Bereitet ein Release vor (PC, im Repo, auf aktuellem main):
#   bash scripts/release.sh 0.1.0            -> Branch release/v0.1.0
#   bash scripts/release.sh 0.1.0 --no-branch
# Setzt die Version in firmware/include/version.h und macht aus „Unreleased“ im
# CHANGELOG.md den Abschnitt der Version. Danach: Commit, PR „chore: release vX.Y.Z“.
set -euo pipefail
cd "$(dirname "$0")/.."

new=${1:-}
branch=true
[ "${2:-}" = "--no-branch" ] && branch=false

if ! printf '%s' "$new" | grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+(-[0-9A-Za-z.]+)?$'; then
  echo "Aufruf: bash scripts/release.sh X.Y.Z[-rc.N] [--no-branch]" >&2; exit 1
fi
cur=$(sed -n 's/^#define AQUAPILOT_VERSION "\(.*\)"$/\1/p' firmware/include/version.h)
if [ "$(printf '%s\n%s\n' "${cur%%-*}" "${new%%-*}" | sort -V | head -n1)" != "${cur%%-*}" ]; then
  echo "Neue Version $new ist kleiner als $cur" >&2; exit 1
fi
if ! awk '/^## \[Unreleased\]/{f=1;next} /^## \[/{f=0} f' CHANGELOG.md | grep -q '^- '; then
  echo "Abschnitt [Unreleased] im CHANGELOG.md ist leer" >&2; exit 1
fi

if [ "$branch" = true ]; then git switch -c "release/v$new"; fi
sed -i "s/^#define AQUAPILOT_VERSION \".*\"$/#define AQUAPILOT_VERSION \"$new\"/" firmware/include/version.h
today=$(date +%Y-%m-%d)
sed -i "s/^## \[Unreleased\]$/## [Unreleased]\n\n## [$new] - $today/" CHANGELOG.md
bash scripts/check-version.sh
echo "Fertig. Jetzt committen und PR 'chore: release v$new' anlegen."
