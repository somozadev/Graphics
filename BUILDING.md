# Building Somine

CMake project for Windows and macOS. Every dependency is vendored in `external/` and built from source
(GLFW 3.4, Assimp 5.4.3, glad for OpenGL 4.1 core, glm, Dear ImGui, stb), so you only need the toolchain.
The first build takes a few minutes because of Assimp; after that it is incremental.

Targets:

| Target | What it is |
|---|---|
| `somine_renderer` | the renderer library |
| `playground` | test app that drives the renderer (the one you normally run) |
| `legacy` | the original renderer, for comparison until milestone M6 |

Both executables find their files through absolute paths baked in at configure time, so they run
correctly from any IDE or terminal without setting a working directory.

## CLion and Rider (Windows and macOS)

1. *File → Open…* and pick the **repo root** (the folder with `CMakeLists.txt`); open it as a CMake project.
2. The IDE reads `CMakePresets.json`: enable the preset for your OS (`mac` or `windows`) in
   *Settings → Build, Execution, Deployment → CMake* if it isn't already.
3. Pick the `playground` (or `legacy`) run configuration and Run/Debug.

The renderer and playground discover files under their source directories with
`GLOB_RECURSE CONFIGURE_DEPENDS`. Skip adding individual files to the target in the IDE.
If CLion misses an internal include, use *Tools → CMake → Reload CMake Project*.

## macOS (terminal)

Requirements: Xcode Command Line Tools, CMake ≥ 3.22, Ninja (`brew install cmake ninja`).

```sh
cmake --preset mac                                # configure -> build/mac
cmake --build --preset mac                        # build everything
cmake --build --preset mac --target run           # build + run playground
cmake --build --preset mac --target run-legacy    # build + run the old renderer
```

## Windows (Visual Studio 2022 or terminal)

Requirements: Visual Studio 2022 with "Desktop development with C++".

- Visual Studio: *File → Open → Folder…* on the repo root, choose the `windows` preset, select `playground.exe`, F5.
- Developer PowerShell: same commands as macOS with `--preset windows`.

## Notes

- macOS supports OpenGL up to 4.1 core, which is the renderer's target. The Apple driver is stricter than
  NVIDIA's and has no `KHR_debug`; on Windows debug builds the renderer prints driver messages via `KHR_debug`.
- Edit [the unlit shaders](renderer/shaders/README.md) and click **Reload Shaders** in the playground. A failed reload keeps the last working program.
- `compile_commands.json` is written to `build/mac` (`.clangd` points there).
