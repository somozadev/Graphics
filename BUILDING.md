# Building Somine

CMake project for Windows and macOS. Every dependency is vendored in `external/` and built from source
(GLFW 3.4, Assimp 5.4.3, glad, glm, Dear ImGui, stb), so you only need the toolchain. The first build
takes a few minutes because of Assimp; after that it is incremental.

The program switches its working directory to the repo root at startup, so `resources/...` resolves
no matter where it is launched from: no working-directory setup is needed in any IDE.

## Rider (Windows and macOS)

1. *File → Open…* and pick the **repo root** (the folder with `CMakeLists.txt`). Open it as a CMake project.
2. Rider reads `CMakePresets.json`: enable the preset for your OS (`mac` or `windows`) in
   *Settings → Build, Execution, Deployment → CMake* if it is not already selected.
3. Pick the `Somine` run configuration and Run/Debug.

## macOS (terminal)

Requirements: Xcode Command Line Tools, CMake ≥ 3.22, Ninja (`brew install cmake ninja`).

```sh
cmake --preset mac                          # configure -> build/mac
cmake --build --preset mac                  # build
cmake --build --preset mac --target run     # build + run
```

## Windows (Visual Studio 2022 or terminal)

Requirements: Visual Studio 2022 with "Desktop development with C++".

- Visual Studio: *File → Open → Folder…* on the repo root, choose the `windows` preset, F5.
- Developer PowerShell: same commands as macOS with `--preset windows`.

## Notes

- macOS supports OpenGL up to 4.1 core. The Apple driver is stricter than NVIDIA's, so some shader and
  sampler errors only show up there; it's a good place to catch bugs.
- Shaders are read from `resources/shaders` at runtime: editing one only needs a restart, not a rebuild.
- `compile_commands.json` is written to the build folder (for clangd).
