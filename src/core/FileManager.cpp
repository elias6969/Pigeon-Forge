#include "pigeon/FileManager.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace pigeon {
namespace {

bool IsTextFile(const std::filesystem::path& sourceName) {
  if (sourceName.extension() == ".template") {
    return true;
  }

  // Extensions we are willing to run the placeholder pass over.
  // Anything else (png, ico, spv, ttf, ...) is copied byte for byte.
  static const std::set<std::string> kTextExtensions = {
      ".c",    ".cc",   ".cmake", ".comp", ".cpp", ".frag", ".glsl",
      ".h",    ".hlsl", ".hpp",   ".in",   ".json", ".md",   ".ps1",
      ".sh",   ".txt",  ".vert"};
  return kTextExtensions.count(sourceName.extension().string()) > 0;
}

std::filesystem::path OutputName(const std::filesystem::path& sourceName) {
  if (sourceName.extension() != ".template") {
    return sourceName;
  }
  // "CMakeLists.txt.template" -> "CMakeLists.txt"
  // ".gitignore.template" -> ".gitignore"
  std::string name = sourceName.string();
  constexpr std::string_view kSuffix = ".template";
  name.erase(name.size() - kSuffix.size());
  return name;
}

std::string ReadFile(const std::filesystem::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("Cannot read " + path.string());
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

void WriteFile(const std::filesystem::path& path, const std::string& data) {
  std::filesystem::create_directories(path.parent_path());
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    throw std::runtime_error("Cannot write " + path.string());
  }
  out << data;
}

void CopyOne(const std::filesystem::directory_entry& entry,
             const std::filesystem::path& destination,
             const std::map<std::string, std::string>& variables,
             const std::set<std::string>& skipFileNames) {
  const std::string name = entry.path().filename().string();
  if (skipFileNames.count(name) > 0) {
    return;
  }
  // A template should not ship build output or a nested git checkout.
  if (!name.empty() && name[0] == '.' && entry.is_directory()) {
    return;
  }

  if (entry.is_directory()) {
    std::filesystem::create_directories(destination);
    for (const auto& child : std::filesystem::directory_iterator(entry.path())) {
      CopyOne(child, destination / OutputName(child.path().filename()), variables,
              skipFileNames);
    }
    return;
  }

  if (!entry.is_regular_file()) {
    return;
  }

  if (IsTextFile(entry.path().filename())) {
    WriteFile(destination,
              FileManager::ApplyPlaceholders(ReadFile(entry.path()), variables));
    return;
  }

  std::filesystem::create_directories(destination.parent_path());
  std::filesystem::copy_file(entry.path(), destination,
                             std::filesystem::copy_options::overwrite_existing);
}

}  // namespace

std::string FileManager::ApplyPlaceholders(
    std::string text,
    const std::map<std::string, std::string>& variables) {
  for (const auto& [key, value] : variables) {
    const std::string token = "{{" + key + "}}";
    std::size_t at = 0;
    while ((at = text.find(token, at)) != std::string::npos) {
      text.replace(at, token.size(), value);
      at += value.size();
    }
  }
  return text;
}

void FileManager::CopyTree(const std::filesystem::path& from,
                           const std::filesystem::path& to,
                           const std::map<std::string, std::string>& variables,
                           const std::set<std::string>& skipFileNames) {
  if (!std::filesystem::is_directory(from)) {
    throw std::runtime_error("Template folder not found: " + from.string());
  }
  std::filesystem::create_directories(to);
  for (const auto& child : std::filesystem::directory_iterator(from)) {
    CopyOne(child, to / OutputName(child.path().filename()), variables, skipFileNames);
  }
}

}  // namespace pigeon
