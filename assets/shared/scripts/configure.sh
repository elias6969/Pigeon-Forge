#!/usr/bin/env bash
# Write the CMake build tree into ./build.
# Usage: scripts/configure.sh [Debug|Release]
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
config="${1:-Debug}"
cmake -S "$root" -B "$root/build" -DCMAKE_BUILD_TYPE="$config"
