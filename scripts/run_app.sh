#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
APP="$ROOT/build/app/library_catalogue_app"

if [[ ! -x "$APP" ]]; then
  "$ROOT/scripts/build_and_test.sh"
fi

cd "$ROOT"
exec "$APP" "$@"
