#include "pigeon/Paths.h"
#include "pigeon/ProjectGenerator.h"

#include <iostream>
#include <string>

namespace {

void PrintUsage() {
  std::cout
      << "pigeon-gen — create a C++ project from a Pigeon Forge template\n"
      << "\n"
      << "Usage:\n"
      << "  pigeon-gen list\n"
      << "  pigeon-gen generate <template> <ProjectName> <parent-directory> [--std 17|20|23]\n"
      << "\n"
      << "Templates live in assets/templates. Each folder with a pigeon.json\n"
      << "is offered here and in the window. Shared files (core headers,\n"
      << "scripts) live in assets/shared and are copied into every project.\n"
      << "Set PIGEON_ASSETS if the assets folder is not next to the program.\n";
}

void PrintList(const pigeon::ProjectGenerator& generator) {
  for (const auto& info : generator.Templates()) {
    std::cout << info.id << "\t" << info.name << "\n";
    if (!info.description.empty()) {
      std::cout << "    " << info.description << "\n";
    }
  }
}

int Generate(const pigeon::ProjectGenerator& generator, int argc, char** argv) {
  if (argc < 5) {
    PrintUsage();
    return 1;
  }

  pigeon::GenerateRequest request;
  request.templateId = argv[2];
  request.projectName = argv[3];
  request.parentDirectory = argv[4];

  for (int i = 5; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--std") {
      if (i + 1 >= argc) {
        std::cerr << "--std needs 17, 20, or 23.\n";
        return 1;
      }
      request.cxxStandard = argv[++i];
    } else {
      std::cerr << "Unknown option: " << arg << "\n";
      PrintUsage();
      return 1;
    }
  }

  const pigeon::GenerateResult result = generator.Generate(request);
  std::cout << result.projectDirectory.string() << "\n";
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  try {
    const pigeon::ProjectGenerator generator(pigeon::FindAssetsRoot());
    if (argc < 2 || std::string(argv[1]) == "help" || std::string(argv[1]) == "--help") {
      PrintUsage();
      std::cout << "\nTemplates:\n";
      PrintList(generator);
      return argc < 2 ? 1 : 0;
    }
    if (std::string(argv[1]) == "list") {
      PrintList(generator);
      return 0;
    }
    if (std::string(argv[1]) == "generate") {
      return Generate(generator, argc, argv);
    }
    std::cerr << "Unknown command: " << argv[1] << "\n";
    PrintUsage();
    return 1;
  } catch (const std::exception& ex) {
    std::cerr << ex.what() << "\n";
    return 1;
  }
}
