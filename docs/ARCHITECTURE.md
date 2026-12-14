# Project layout

The full design (decisions, public API, frame structure, milestones) is in
[RENDERER_DESIGN.md](RENDERER_DESIGN.md). This file is the quick map.

```
Graphics/
├── renderer/      somine_renderer — the library
│   ├── include/somine/   public API (Renderer.h, RenderSettings.h, ...); the only thing a host sees
│   ├── src/              private implementation (gl/, resources/, frame/, passes/ as they appear)
│   └── shaders/          the renderer's GLSL (#version 410 core)
├── playground/    playground — test app: window (GLFW), input, ImGui panels, asset import, demo scenes
│   ├── src/
│   └── assets/           models + textures
├── legacy/        legacy — the original renderer, kept building for comparison; deleted at M6
├── external/      vendored third-party code (glfw, assimp, glad 4.1 core, glm, imgui, stb); never edited
└── docs/
```

## Dependency rule

```
playground ──> somine_renderer ──> glad (private), glm (public)
    └──> glfw, imgui, assimp, stb
```

- The renderer never includes GLFW, ImGui, Assimp or stb, and its public headers never include GL.
- The playground never calls OpenGL directly; everything goes through `somine::Renderer`.
- `legacy` depends on nothing new and nothing depends on it.
