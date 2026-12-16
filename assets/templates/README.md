# Templates

Each subdirectory here is one C++ starter. Pigeon Forge lists a folder when it contains `pigeon.json`.

```json
{
  "name": "Name shown in the window",
  "description": "One or two sentences shown under the template list.",
  "order": 40,
  "folders": ["src", "include", "assets", "scripts"]
}
```

`order` sorts the list. `folders` are created even if they start out empty.

## What gets copied

1. `assets/shared/` is copied first. That is the core every project has: `include/core/Log.h`, `include/core/Clock.h`, the `scripts/` build helpers, `cmake/Warnings.cmake`, and `.gitignore`.
2. This template folder is copied on top. A file with the same relative path replaces the shared one.
3. `{{PROJECT_NAME}}` and `{{CXX_VERSION}}` are replaced in source, scripts, and any file whose name ends in `.template`. The `.template` suffix is removed, so `main.cpp.template` becomes `main.cpp`.
4. `pigeon.json` itself is not copied into the new project.

Binary files (images, fonts) are copied unchanged. Drop them in the template folder and they ship with the project.

## Add a template

From the repository root:

```bash
./scripts/new-template.sh my_engine "My Engine"
```

That creates `assets/templates/my_engine` with a manifest, a CMake file, and a `main`. Then fill in the sources. The window and `pigeon-gen list` pick it up the next time they start. No C++ in the generator has to change.

## Add a script

- Every project: put the script in `assets/shared/scripts/`.
- One template: put it in that template's `scripts/` folder.
- Name it `something.sh.template` (or `.ps1.template`) when the text needs `{{PROJECT_NAME}}`.

Shell scripts are marked executable when the project is generated.
