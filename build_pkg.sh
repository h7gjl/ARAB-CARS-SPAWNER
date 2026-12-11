#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

MODE="${1:-host-test}"

case "$MODE" in
  host-test)
    exec make host-test
    ;;
  check-ps4-env)
    exec make check-ps4-env
    ;;
  device-prx)
    exec make device-prx
    ;;
  pkg)
    exec make pkg
    ;;
  *)
    echo "Usage: $0 [host-test|check-ps4-env|device-prx|pkg]" >&2
    exit 64
    ;;
esac
