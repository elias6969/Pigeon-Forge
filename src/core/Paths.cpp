#include "pigeon/Paths.h"

#include <cstdlib>
#include <stdexcept>
#include <system_error>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace pigeon {
namespace {

namespace fs = std::filesystem;

bool IsAssetsRoot(const fs::path& path) {
  return fs::is_directory(path / "templates") && fs::is_directory(path / "shared");
}

fs::path ExecutableDir() {
#if defined(__linux__)
  std::error_code error;
  const fs::path exe = fs::read_symlink("/proc/self/exe", error);
  if (!error) {
    return exe.parent_path();
  }
#elif defined(_WIN32)
  wchar_t buffer[32768];
  const DWORD length = GetModuleFileNameW(nullptr, buffer, 32768);
  if (length > 0 && length < 32768) {
    return fs::path(buffer).parent_path();
  }
#elif defined(__APPLE__)
  char buffer[4096];
  uint32_t size = sizeof(buffer);
  if (_NSGetExecutablePath(buffer, &size) == 0) {
    return fs::weakly_canonical(buffer).parent_path();
  }
#endif
  return fs::current_path();
}

fs::path WalkForAssets(fs::path start) {
  for (int i = 0; i < 8 && !start.empty(); ++i) {
    if (IsAssetsRoot(start / "assets")) {
      return start / "assets";
    }
    if (IsAssetsRoot(start)) {
      return start;
    }
    const fs::path parent = start.parent_path();
    if (parent == start) {
      break;
    }
    start = parent;
  }
  return {};
}

}  // namespace

fs::path FindAssetsRoot() {
  if (const char* fromEnv = std::getenv("PIGEON_ASSETS")) {
    const fs::path candidate(fromEnv);
    if (IsAssetsRoot(candidate)) {
      return fs::weakly_canonical(candidate);
    }
    throw std::runtime_error(
        std::string("PIGEON_ASSETS does not look like an assets folder: ") + fromEnv);
  }

  if (fs::path found = WalkForAssets(ExecutableDir()); !found.empty()) {
    return fs::weakly_canonical(found);
  }
  if (fs::path found = WalkForAssets(fs::current_path()); !found.empty()) {
    return fs::weakly_canonical(found);
  }

  throw std::runtime_error(
      "Could not find the assets folder (templates/ and shared/). "
      "Set PIGEON_ASSETS to that directory.");
}

}  // namespace pigeon
