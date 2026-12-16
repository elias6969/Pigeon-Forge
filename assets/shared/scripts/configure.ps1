# Write the CMake build tree into .\build.
# Usage: .\scripts\configure.ps1 [-Config Debug|Release]
param([string]$Config = "Debug")
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
cmake -S $root -B (Join-Path $root "build") -DCMAKE_BUILD_TYPE $Config
