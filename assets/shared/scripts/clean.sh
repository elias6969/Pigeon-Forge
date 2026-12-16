#!/usr/bin/env bash
# Delete the build tree. The next build configures from scratch.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
rm -rf "$root/build"
