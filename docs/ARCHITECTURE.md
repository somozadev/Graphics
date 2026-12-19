# Project layout

The full design (decisions, public API, frame structure, milestones) is in
[RENDERER_DESIGN.md](RENDERER_DESIGN.md). This file is the quick map.

```
Graphics/
├── renderer/      somine_renderer — the library
│   ├── include/somine/   public API (Renderer.h, RenderSettings.h, ...); the only thing a host sees
│   ├── src/              private implementation (gl/, resources/, frame/, passes/ as they appear)
│   └── shaders/          the renderer's GLSL (#version 410 core)
├── playground/    playground — test app: window (GLFW), input, ImGui panels, procedural geometry, camera
│   ├── src/
│   └── assets/           models + textures
├── legacy/        legacy — the original renderer, kept building for comparison; deleted at M6
├── external/      vendored third-party code (glfw, assimp, glad 4.1 core, glm, imgui, stb); never edited
└── docs/
```

## Dependency rule

```
playground ──> somine_renderer ──> glad (private), glm (public)
    └──> glfw, imgui (asset import planned for M2)
```

- The renderer never includes GLFW, ImGui, Assimp or stb, and its public headers never include GL.
- The playground never calls OpenGL directly; everything goes through `somine::Renderer`.
- `legacy` depends on nothing new and nothing depends on it.

## Current frame (M1)

The host creates a GL context, supplies the framebuffer size in pixels and the shader
directory, then uploads indexed geometry with `createMesh`. Keep the returned
`MeshHandle` for subsequent frames. Meshes currently live until renderer destruction.

1. The playground builds `CameraData` and edits `RenderSettings` through ImGui.
2. `beginFrame(camera)` resets the queue and counters, applies debug settings and clears.
3. Each `submit(mesh, model)` queues a handle and a copy of the model matrix.
4. `endFrame()` draws the queue with the unlit program. The playground draws its UI
   and swaps buffers. Destroy the renderer while the context is still current.

See [Renderer.h](../renderer/include/somine/Renderer.h) for the current API.
