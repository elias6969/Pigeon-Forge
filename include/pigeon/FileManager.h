#pragma once

#include <filesystem>
#include <map>
#include <set>
#include <string>

namespace pigeon {

// Copies template trees and fills in {{PLACEHOLDER}} tokens.
//
// A file is treated as text when its extension is a known source/script type,
// or when its name ends in ".template". The ".template" suffix is removed on
// the way out, so "main.cpp.template" lands as "main.cpp". Binary files are
// copied unchanged, which is how a template can ship images and fonts.
class FileManager {
public:
  static std::string ApplyPlaceholders(
      std::string text,
      const std::map<std::string, std::string>& variables);

  // Copies the *contents* of `from` into `to` (not `from` itself as a child).
  // `skipFileNames` matches the file name only, so "pigeon.json" is skipped
  // at any depth. Directories whose names start with '.' are skipped.
  static void CopyTree(
      const std::filesystem::path& from,
      const std::filesystem::path& to,
      const std::map<std::string, std::string>& variables,
      const std::set<std::string>& skipFileNames);
};

}  // namespace pigeon
