# Delete the build tree. The next build configures from scratch.
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$build = Join-Path $root "build"
if (Test-Path $build) {
  Remove-Item -Recurse -Force $build
}
