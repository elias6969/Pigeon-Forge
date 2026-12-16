#include "pigeon/ProjectGenerator.h"

#include "pigeon/FileManager.h"

#include <cctype>
#include <map>
#include <stdexcept>

namespace pigeon {
namespace {

bool IsValidProjectName(const std::string& name) {
  // CMake target names and C++ identifiers we bake into source. Keep the
  // rule strict so a generated project always configures.
  if (name.empty() || name.size() > 64) {
    return false;
  }
  const unsigned char first = static_cast<unsigned char>(name.front());
  if (!std::isalpha(first) && name.front() != '_') {
    return false;
  }
  for (char c : name) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (!std::isalnum(u) && c != '_') {
      return false;
    }
  }
  return true;
}

bool IsSupportedStandard(const std::string& standard) {
  return standard == "17" || standard == "20" || standard == "23";
}

bool IsSafeFolder(const std::string& folder) {
  if (folder.empty() || folder == "." || folder == "..") {
    return false;
  }
  return folder.find("..") == std::string::npos &&
         folder.find(':') == std::string::npos;
}

void MakeScriptsExecutable(const std::filesystem::path& scriptsDir) {
  namespace fs = std::filesystem;
  if (!fs::is_directory(scriptsDir)) {
    return;
  }
  const fs::perms exec = fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec;
  const fs::perms read = fs::perms::owner_read | fs::perms::group_read | fs::perms::others_read;
  const fs::perms write = fs::perms::owner_write;
  for (const auto& entry : fs::directory_iterator(scriptsDir)) {
    if (entry.is_regular_file() && entry.path().extension() == ".sh") {
      fs::permissions(entry.path(), read | write | exec);
    }
  }
}

}  // namespace

ProjectGenerator::ProjectGenerator(std::filesystem::path assetsRoot)
    : assets_(std::move(assetsRoot)), catalog_(assets_ / "templates") {
  if (!std::filesystem::is_directory(assets_ / "shared")) {
    throw std::runtime_error("Shared project files not found: " +
                             (assets_ / "shared").string());
  }
}

GenerateResult ProjectGenerator::Generate(const GenerateRequest& request) const {
  if (!IsValidProjectName(request.projectName)) {
    throw std::runtime_error(
        "Project name must start with a letter or underscore and use only "
        "letters, digits, and underscores.");
  }
  if (!IsSupportedStandard(request.cxxStandard)) {
    throw std::runtime_error("C++ standard must be 17, 20, or 23.");
  }
  if (request.parentDirectory.empty()) {
    throw std::runtime_error("Choose a folder to create the project in.");
  }

  const TemplateInfo* info = catalog_.Find(request.templateId);
  if (info == nullptr) {
    throw std::runtime_error("Unknown template \"" + request.templateId + "\".");
  }
  if (!std::filesystem::is_regular_file(info->directory / "CMakeLists.txt.template")) {
    throw std::runtime_error("Template \"" + info->id +
                             "\" is missing CMakeLists.txt.template.");
  }
  for (const auto& folder : info->folders) {
    if (!IsSafeFolder(folder)) {
      throw std::runtime_error("Template \"" + info->id +
                               "\" has an unsafe folder name: " + folder);
    }
  }

  const std::filesystem::path projectDir = request.parentDirectory / request.projectName;
  if (std::filesystem::exists(projectDir)) {
    throw std::runtime_error("A file or folder already exists at " + projectDir.string());
  }

  const std::map<std::string, std::string> variables = {
      {"PROJECT_NAME", request.projectName},
      {"CXX_VERSION", request.cxxStandard},
  };

  try {
    std::filesystem::create_directories(projectDir);
    // Shared first, template second. Same relative path in the template wins.
    FileManager::CopyTree(assets_ / "shared", projectDir, variables, {});
    FileManager::CopyTree(info->directory, projectDir, variables, {"pigeon.json"});
    for (const auto& folder : info->folders) {
      std::filesystem::create_directories(projectDir / folder);
    }
    MakeScriptsExecutable(projectDir / "scripts");
  } catch (...) {
    std::error_code ignored;
    std::filesystem::remove_all(projectDir, ignored);
    throw;
  }

  return GenerateResult{projectDir};
}

}  // namespace pigeon
