#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v g++ >/dev/null || ! command -v make >/dev/null || ! /usr/bin/python3 -c 'import PyQt5.QtWidgets' 2>/dev/null; then
  echo 'Missing dependencies. Run: bash scripts/install_ubuntu_deps.sh'
  exit 2
fi
make --no-print-directory -s -j"${JOBS:-2}" -f lab/build.mk
case "${1:-}" in
  --test) /usr/bin/python3 lab/live_test.py; /usr/bin/python3 lab/checks.py; QT_QPA_PLATFORM=offscreen /usr/bin/python3 lab/ui_test.py; /usr/bin/python3 lab/guide_test.py ;;
  --cpp) cmake -S . -B build-cpp >/dev/null && cmake --build build-cpp -j"${JOBS:-2}" --target library_catalogue_app && exec build-cpp/app/library_catalogue_app ;;
  --graphs) /usr/bin/python3 lab/experiments.py ;;
  --kernel) exec /usr/bin/python3 -u lab/xv6_test.py ;;
  --advanced) exec /usr/bin/python3 lab/dashboard.py ;;
  --guide) exec /usr/bin/python3 lab/guide.py ;;
  *) exec /usr/bin/python3 lab/live.py "$@" ;;
esac
