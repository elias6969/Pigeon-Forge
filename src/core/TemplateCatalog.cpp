#include "pigeon/TemplateCatalog.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace pigeon {
namespace {

// pigeon.json is a small, strict subset of JSON: one object whose values are
// strings, non-negative integers, or arrays of strings. Nested objects and
// arrays are accepted only so unknown keys can be skipped without losing
// the parser's place. The subset is documented in assets/templates/README.md.
class JsonParser {
public:
  JsonParser(std::string text, std::string file)
      : text_(std::move(text)), file_(std::move(file)) {}

  TemplateInfo Parse(std::string id, std::filesystem::path directory) {
    TemplateInfo info;
    info.id = std::move(id);
    info.directory = std::move(directory);
    info.name = info.id;

    Skip();
    Expect('{');
    Skip();
    if (Peek() == '}') {
      Get();
      Finish();
      return info;
    }

    for (;;) {
      const std::string key = ParseString();
      Skip();
      Expect(':');
      Skip();
      if (key == "name") {
        info.name = ParseString();
      } else if (key == "description") {
        info.description = ParseString();
      } else if (key == "order") {
        info.order = ParseInt();
      } else if (key == "folders") {
        info.folders = ParseStringArray();
      } else {
        SkipValue();
      }
      Skip();
      if (Peek() == ',') {
        Get();
        Skip();
        continue;
      }
      Expect('}');
      break;
    }
    Finish();
    if (info.name.empty()) {
      Error("\"name\" must not be empty");
    }
    return info;
  }

private:
  [[noreturn]] void Error(const std::string& message) const {
    throw std::runtime_error(file_ + ":" + std::to_string(line_) + ": " + message);
  }

  char Peek() const {
    return index_ < text_.size() ? text_[index_] : '\0';
  }

  char Get() {
    if (index_ >= text_.size()) {
      Error("unexpected end of file");
    }
    const char c = text_[index_++];
    if (c == '\n') {
      ++line_;
    }
    return c;
  }

  void Skip() {
    while (true) {
      const char c = Peek();
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
        Get();
        continue;
      }
      break;
    }
  }

  void Expect(char wanted) {
    if (Peek() != wanted) {
      Error(std::string("expected '") + wanted + "'");
    }
    Get();
  }

  void Finish() {
    Skip();
    if (Peek() != '\0') {
      Error("unexpected trailing data");
    }
  }

  std::string ParseString() {
    if (Peek() != '"') {
      Error("expected a string");
    }
    Get();
    std::string out;
    while (Peek() != '"') {
      if (Peek() == '\0' || Peek() == '\n') {
        Error("unterminated string");
      }
      char c = Get();
      if (c != '\\') {
        out.push_back(c);
        continue;
      }
      const char escaped = Get();
      switch (escaped) {
        case '"':
        case '\\':
        case '/':
          out.push_back(escaped);
          break;
        case 'n':
          out.push_back('\n');
          break;
        case 't':
          out.push_back('\t');
          break;
        case 'r':
          out.push_back('\r');
          break;
        default:
          Error("unsupported string escape");
      }
    }
    Get();
    return out;
  }

  int ParseInt() {
    if (!std::isdigit(static_cast<unsigned char>(Peek()))) {
      Error("expected a non-negative integer");
    }
    int value = 0;
    while (std::isdigit(static_cast<unsigned char>(Peek()))) {
      value = value * 10 + (Get() - '0');
    }
    return value;
  }

  std::vector<std::string> ParseStringArray() {
    Expect('[');
    std::vector<std::string> values;
    Skip();
    if (Peek() == ']') {
      Get();
      return values;
    }
    for (;;) {
      Skip();
      values.push_back(ParseString());
      Skip();
      if (Peek() == ',') {
        Get();
        continue;
      }
      Expect(']');
      break;
    }
    return values;
  }

  void SkipValue() {
    if (Peek() == '"') {
      ParseString();
      return;
    }
    if (Peek() == '{') {
      Get();
      Skip();
      if (Peek() == '}') {
        Get();
        return;
      }
      for (;;) {
        Skip();
        ParseString();
        Skip();
        Expect(':');
        Skip();
        SkipValue();
        Skip();
        if (Peek() == ',') {
          Get();
          continue;
        }
        Expect('}');
        break;
      }
      return;
    }
    if (Peek() == '[') {
      Get();
      Skip();
      if (Peek() == ']') {
        Get();
        return;
      }
      for (;;) {
        Skip();
        SkipValue();
        Skip();
        if (Peek() == ',') {
          Get();
          continue;
        }
        Expect(']');
        break;
      }
      return;
    }
    if (std::isalpha(static_cast<unsigned char>(Peek()))) {
      while (std::isalpha(static_cast<unsigned char>(Peek()))) {
        Get();
      }
      return;
    }
    if (Peek() == '-' || std::isdigit(static_cast<unsigned char>(Peek()))) {
      if (Peek() == '-') {
        Get();
      }
      if (!std::isdigit(static_cast<unsigned char>(Peek()))) {
        Error("expected a number");
      }
      while (std::isdigit(static_cast<unsigned char>(Peek()))) {
        Get();
      }
      return;
    }
    Error("expected a value");
  }

  std::string text_;
  std::string file_;
  std::size_t index_ = 0;
  int line_ = 1;
};

std::string ReadAll(const std::filesystem::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("Cannot read " + path.string());
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

std::vector<std::string> DefaultFolders() {
  return {"src", "include", "assets", "scripts"};
}

}  // namespace

TemplateCatalog::TemplateCatalog(std::filesystem::path templatesRoot) {
  namespace fs = std::filesystem;
  if (!fs::is_directory(templatesRoot)) {
    throw std::runtime_error("Templates folder not found: " + templatesRoot.string());
  }

  for (const auto& entry : fs::directory_iterator(templatesRoot)) {
    if (!entry.is_directory()) {
      continue;
    }
    const fs::path manifest = entry.path() / "pigeon.json";
    if (!fs::is_regular_file(manifest)) {
      // A folder without a manifest is notes or work in progress, not a template.
      continue;
    }
    JsonParser parser(ReadAll(manifest), manifest.string());
    TemplateInfo info = parser.Parse(entry.path().filename().string(), entry.path());
    if (info.folders.empty()) {
      info.folders = DefaultFolders();
    }
    templates_.push_back(std::move(info));
  }

  std::sort(templates_.begin(), templates_.end(),
            [](const TemplateInfo& a, const TemplateInfo& b) {
              if (a.order != b.order) {
                return a.order < b.order;
              }
              return a.name < b.name;
            });

  if (templates_.empty()) {
    throw std::runtime_error("No templates found in " + templatesRoot.string());
  }
}

const TemplateInfo* TemplateCatalog::Find(const std::string& id) const {
  for (const auto& info : templates_) {
    if (info.id == id) {
      return &info;
    }
  }
  return nullptr;
}

}  // namespace pigeon
