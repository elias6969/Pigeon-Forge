#!/usr/bin/env bash
# Build the project. Configures first when ./build does not exist yet.
# Usage: scripts/build.sh [Debug|Release]
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
config="${1:-Debug}"
if [[ ! -f "$root/build/CMakeCache.txt" ]]; then
  "$root/scripts/configure.sh" "$config"
fi
cmake --build "$root/build" --parallel
