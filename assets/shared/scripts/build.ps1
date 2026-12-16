# Build the project. Configures first when .\build does not exist yet.
# Usage: .\scripts\build.ps1 [-Config Debug|Release]
param([string]$Config = "Debug")
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$build = Join-Path $root "build"
if (-not (Test-Path (Join-Path $build "CMakeCache.txt"))) {
  & (Join-Path $PSScriptRoot "configure.ps1") -Config $Config
}
cmake --build $build --config $Config --parallel
