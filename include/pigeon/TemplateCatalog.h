#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace pigeon {

// One starter project the user can generate.
//
// `id` is the directory name under assets/templates and is what the CLI uses.
// `name` and `description` come from that directory's pigeon.json and are
// what the window shows. `folders` are created even when the template has no
// files in them yet (an empty assets/ directory, for example).
struct TemplateInfo {
  std::string id;
  std::string name;
  std::string description;
  int order = 1000;
  std::vector<std::string> folders;
  std::filesystem::path directory;
};

// Reads assets/templates/*/pigeon.json.
//
// Adding a C++ starter is a new folder plus a manifest. The app and the CLI
// pick it up on the next launch; no generator code has to change.
// See assets/templates/README.md for the manifest fields.
class TemplateCatalog {
public:
  explicit TemplateCatalog(std::filesystem::path templatesRoot);

  const std::vector<TemplateInfo>& Templates() const { return templates_; }

  // Returns nullptr when `id` is not a known template.
  const TemplateInfo* Find(const std::string& id) const;

private:
  std::vector<TemplateInfo> templates_;
};

}  // namespace pigeon
