#!/usr/bin/env bash
# Compile shaders/*.vert and shaders/*.frag into build/shaders.
# The CMake build does this on its own; run this when you want the SPIR-V
# without recompiling the C++ sources.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
out="$root/build/shaders"
mkdir -p "$out"

compile() {
  local src="$1"
  local dst="$2"
  if command -v glslc >/dev/null 2>&1; then
    glslc "$src" -o "$dst"
  elif command -v glslangValidator >/dev/null 2>&1; then
    glslangValidator -V "$src" -o "$dst"
  else
    echo "Install glslc or glslangValidator (they ship with the Vulkan SDK)." >&2
    exit 1
  fi
}

compile "$root/shaders/triangle.vert" "$out/triangle.vert.spv"
compile "$root/shaders/triangle.frag" "$out/triangle.frag.spv"
echo "Wrote SPIR-V into $out"
