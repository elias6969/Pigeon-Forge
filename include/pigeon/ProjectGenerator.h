#pragma once

#include "pigeon/TemplateCatalog.h"

#include <filesystem>
#include <string>
#include <vector>

namespace pigeon {

// What the window and the CLI both hand to the generator.
// `parentDirectory` is the folder the project directory is created inside,
// not the project directory itself.
struct GenerateRequest {
  std::string templateId;
  std::string projectName;
  std::filesystem::path parentDirectory;
  std::string cxxStandard = "20";
};

struct GenerateResult {
  std::filesystem::path projectDirectory;
};

// Builds a project from assets/shared and one template directory.
//
// Copy order is the extension point:
//   1. assets/shared is copied first (core headers, build scripts, gitignore).
//   2. The chosen template is copied on top, so it can replace a shared file
//      by using the same relative path, or add files the shared set does not have.
//   3. {{PROJECT_NAME}} and {{CXX_VERSION}} are replaced in text and in
//      any file that was named "*.template".
//
// A failed copy deletes the half-written project directory.
class ProjectGenerator {
public:
  explicit ProjectGenerator(std::filesystem::path assetsRoot);

  const std::filesystem::path& AssetsRoot() const { return assets_; }
  const std::vector<TemplateInfo>& Templates() const { return catalog_.Templates(); }
  const TemplateInfo* Find(const std::string& id) const { return catalog_.Find(id); }

  GenerateResult Generate(const GenerateRequest& request) const;

private:
  std::filesystem::path assets_;
  TemplateCatalog catalog_;
};

}  // namespace pigeon
