#!/usr/bin/env bash
# Prüft, dass die Firmware-Version (firmware/include/version.h) zum CHANGELOG passt.
# Läuft in der CI bei jedem PR und in release.yml.
set -euo pipefail
cd "$(dirname "$0")/.."

version=$(sed -n 's/^#define AQUAPILOT_VERSION "\(.*\)"$/\1/p' firmware/include/version.h)
if [ -z "$version" ]; then
  echo "✗ AQUAPILOT_VERSION in firmware/include/version.h nicht gefunden"; exit 1
fi
if ! printf '%s' "$version" | grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+(-[0-9A-Za-z.]+)?$'; then
  echo "✗ Version $version ist keine gültige SemVer-Nummer"; exit 1
fi
if ! grep -q '^## \[Unreleased\]' CHANGELOG.md; then
  echo "✗ CHANGELOG.md braucht einen Abschnitt ## [Unreleased]"; exit 1
fi
# 0.0.0 = noch kein Release
if [ "$version" != "0.0.0" ] && ! grep -q "^## \[$version\] - " CHANGELOG.md; then
  echo "✗ CHANGELOG.md hat keinen Abschnitt ## [$version] - JJJJ-MM-TT"; exit 1
fi
echo "✓ Version $version"
