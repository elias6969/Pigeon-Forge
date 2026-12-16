# Pigeon Forge

Pigeon Forge generates C++ projects. Pick a starter, name it, and it writes a CMake tree with a small shared core and build scripts. The starters are Console, wxWidgets, OpenGL, Vulkan, DirectX 12, and Raylib.

C# and web starters are not part of this tool.

## Build the tool

CMake 3.16 or newer, and a C++20 compiler. The window also needs wxWidgets. Without wxWidgets, CMake still builds the command-line tool.

```bash
cmake -S . -B build
cmake --build build
```

- `build/ProjectMaker` is the window (only when wxWidgets was found).
- `build/pigeon-gen` creates projects from the terminal.

```bash
./build/pigeon-gen list
./build/pigeon-gen generate console MyProject ~/code --std 20
```

If the executable cannot see `assets/`, set `PIGEON_ASSETS` to that folder.

## What a generated project looks like

```
MyProject/
  CMakeLists.txt
  cmake/            C++ standard and warnings
  include/core/     Log and Clock, copied into every project
  src/              Your program
  assets/           Data files
  scripts/          configure, build, run, clean (sh and ps1)
  shaders/          Graphics starters only
```

```bash
./scripts/configure.sh
./scripts/build.sh
./scripts/run.sh
```

On Windows, use the `.ps1` scripts.

`include/core` is the base. Graphics starters add a window loop and a renderer on top of it (`src/App.cpp`, and `src/gfx` for Vulkan and DirectX). New `.cpp` files under `src/` are picked up by CMake.

## Add a starter or a script

Templates live in `assets/templates`. Each folder with a `pigeon.json` shows up in the window and in `pigeon-gen list`.

```bash
./scripts/new-template.sh my_engine "My Engine"
```

Shared files that every project receives live in `assets/shared`. Put a script there to add it to all starters, or put it in one template's `scripts/` folder to add it to that starter only. `assets/templates/README.md` describes the manifest and the `{{PROJECT_NAME}}` / `{{CXX_VERSION}}` placeholders.

## Starters

| Template | Needs |
| --- | --- |
| Console | A C++ compiler and CMake |
| wxWidgets | wxWidgets 3 |
| OpenGL | OpenGL 3.3. GLFW is downloaded if it is not installed |
| Vulkan | Vulkan loader, headers, and `glslc` or `glslangValidator` |
| DirectX 12 | Windows and the Windows SDK |
| Raylib | git, once, so CMake can download Raylib 5.5 |

Generated projects ask for C++17 or newer. The window offers C++17, C++20, and C++23.
