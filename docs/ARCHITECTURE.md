# Project layout

```
Graphics/
├── CMakeLists.txt  CMakePresets.json  BUILDING.md  README.md
├── docs/                 design notes (this file)
├── external/             third-party code, vendored; never edited
│   ├── assimp/  glfw/  glad/  glm/  imgui/  stb/
│   └── CMakeLists.txt    one target per library
├── resources/            runtime data, loaded by relative path ("resources/...")
│   ├── shaders/  models/  textures/
└── src/                  the engine; includes are written from here: #include "scene/Camera.h"
    ├── main.cpp
    ├── core/             platform & app basics: Window, Helper, Macros (later: Time, Input, Log)
    ├── gl/               thin OpenGL layer: Shader (later: RAII Buffer, VertexArray, Texture, Framebuffer)
    ├── assets/           things loaded from disk: Model, Mesh, Material, Texture, TextureManager
    ├── scene/            what is in the world: Camera, Transform, lights/, primitives/
    ├── renderer/         how the world is drawn: Renderer, passes, PostProcessingStack
    └── ui/               ImGui editor panels: ImguiHandler
```

## Dependency rule

Each layer may only include the layers above it in this list:

1. `core`, `gl`: depend on nothing in `src/` (only external libs)
2. `assets`: `core`, `gl`
3. `scene`: `core`, `gl`, `assets`
4. `renderer`: everything above
5. `ui`: everything above (the renderer must not know ImGui exists)
6. `main.cpp`: wires everything together

The current code still breaks this rule in places (for example `gl/Shader` knows about lights and materials,
`renderer/Renderer` draws ImGui panels, and lights derive from `Model`). Those are the Fase 4 refactors in
the fixing plan; this layout is where the pieces end up.

## Where the Fase 4 pieces go

| Refactor                              | Destination                                  |
|---------------------------------------|----------------------------------------------|
| RAII GL wrappers                      | `src/gl/` (`Buffer`, `VertexArray`, `Texture2D`, `Framebuffer`, `Program`) |
| Lights as plain data + UBO            | `src/scene/lights/` (data), `src/renderer/` (upload) |
| Generic post-processing stack         | `src/renderer/postfx/`                       |
| AssetManager / mesh-vs-instance split | `src/assets/`                                |
| `Scene` class                         | `src/scene/Scene.h`                          |
| `RenderSettings` (UI ↔ renderer)      | `src/renderer/RenderSettings.h`              |
| Input / Time out of Camera & Renderer | `src/core/`                                  |
