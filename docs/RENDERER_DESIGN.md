# Somine Renderer — design

Goal: a self-contained OpenGL renderer library that a future engine can link and drive, plus a
**playground** app used to develop and test it until that engine exists (and afterwards as its demo).

## 1. Key decisions

| Decision | Choice | Why |
|---|---|---|
| Packaging | `somine_renderer` static library + `playground` executable | The engine only has to link the library. The playground is just the first consumer. |
| What the renderer knows | **GPU resources and how to draw. No scene, no window, no input, no UI, no file formats.** | An engine already has its own scene/ECS, windowing and asset pipeline. A renderer that owns those can't be plugged in. |
| How the scene reaches it | **Per-frame submission** (`submit(mesh, material, transform)`, `submit(light)`) | The engine walks its own entities and submits what is visible. No scene graph to keep in sync. |
| Resource references | Typed **handles** (`MeshHandle`, `TextureHandle`, `MaterialHandle`) | No raw pointers or GL ids leak out; the renderer can reload or move resources freely. |
| Dependencies of the library | glad, glm only | GLFW, ImGui and Assimp belong to the playground. GL functions are loaded through a callback the host passes in. |
| OpenGL version | **4.1 core** (was 3.3) | Highest version macOS supports. Adds what we need: cube map arrays (point shadows), dynamically uniform sampler-array indexing, explicit `layout(binding=…)` is 4.2 so we keep setting units from C++. No compute (4.3) or DSA (4.5) — fine. |
| Lighting space | **World space** everywhere | Fixes the local/world mix of the old renderer and is what every later technique assumes. |
| Pipeline | **Forward**, HDR (RGBA16F) target, tonemap at the end | Same feature set as today but correct. Pass structure leaves room for deferred/clustered later. |
| Shading model | Blinn-Phong first (port of the fixed formula), PBR metallic/roughness later | The models already ship metallic/roughness maps; PBR is a natural next step once the base works. |

## 2. Planned repository layout

```
Graphics/
├── CMakeLists.txt  CMakePresets.json
├── renderer/                       # library target: somine_renderer
│   ├── CMakeLists.txt
│   ├── include/somine/             # PUBLIC API — the only thing an engine sees
│   │   ├── Renderer.h
│   │   ├── Handles.h               # MeshHandle, TextureHandle, MaterialHandle
│   │   ├── Types.h                 # MeshData, ImageData, MaterialDesc, CameraData, lights
│   │   └── RenderSettings.h        # toggles/params the UI can tweak; FrameStats
│   ├── src/                        # PRIVATE
│   │   ├── gl/                     # RAII OpenGL layer
│   │   │   Buffer, VertexArray, Texture (2D / 2DArray / CubeArray), Framebuffer,
│   │   │   Program (+ uniform location cache), ShaderLibrary (hot reload), GLState
│   │   ├── resources/              # ResourcePool<T>, Mesh/Texture/Material stores
│   │   ├── frame/                  # RenderQueue (sorted draw items), FrameUniforms (UBOs)
│   │   ├── passes/                 # ShadowPass, ForwardPass, PostFxChain + effects, Present
│   │   └── Renderer.cpp
│   └── shaders/                    # owned by the renderer (later: embedded at build time)
├── playground/                     # executable target: playground
│   ├── CMakeLists.txt
│   ├── src/
│   │   ├── main.cpp  App.{h,cpp}   # GLFW window + main loop
│   │   ├── Input.{h,cpp}  FlyCamera.{h,cpp}
│   │   ├── import/AssimpImporter   # files -> MeshData/ImageData/MaterialDesc
│   │   ├── ui/                     # ImGui panels: settings, lights, stats, models
│   │   └── scenes/                 # demo scenes (the current one, shadow test, etc.)
│   └── assets/                     # models, textures (today's resources/models + textures)
├── legacy/                         # the current src/, kept building as target `legacy`
│                                   # for side-by-side comparison; deleted at the end (M6)
├── external/
└── docs/
```

Dependency rule: `playground` → `somine_renderer` → (glad, glm). Never the other way.
Inside the library: `passes` → `frame`, `resources` → `gl`.

## 3. Proposed API for later milestones

See [the current frame](ARCHITECTURE.md#current-frame-m1) for the working M1 API.
The following sketch includes future materials, lights and resource management.

```cpp
namespace somine {

using GLLoadProc = void* (*)(const char* name);   // e.g. glfwGetProcAddress

struct RendererDesc {
    GLLoadProc  loadProc;          // host owns the window/context; renderer only loads GL functions
    int         width, height;     // framebuffer size in PIXELS
    std::string shaderDir;         // where renderer/shaders lives (until shaders are embedded)
};

class Renderer {
public:
    explicit Renderer(const RendererDesc& desc);
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    // --- resources (CPU data in, handle out) ---
    MeshHandle     createMesh(const MeshData& data);          // positions, normals, uvs, tangents, indices
    TextureHandle  createTexture(const ImageData& image);     // width, height, channels, bytes, isSRGB
    MaterialHandle createMaterial(const MaterialDesc& desc);  // colors, texture handles, shading params
    void destroy(MeshHandle);  void destroy(TextureHandle);  void destroy(MaterialHandle);

    // --- per frame ---
    void resize(int width, int height);                       // pixels; ignores 0x0
    void beginFrame(const CameraData& camera);                 // view, projection, position
    void submit(MeshHandle mesh, MaterialHandle material, const glm::mat4& transform);
    void submit(const DirectionalLight& light);
    void submit(const PointLight& light);
    void submit(const SpotLight& light);
    void endFrame();                                           // runs all passes, presents to the bound framebuffer

    // --- tuning / debug ---
    RenderSettings&   settings();                              // post fx toggles, shadow res, debug views...
    const FrameStats& stats() const;                           // draw calls, triangles, pass timings
    void reloadShaders();                                      // hot reload
};

} // namespace somine
```

Lights are plain data (position, direction, color, intensity, range, cone angles, castsShadows).
Direction is a **vector**, never Euler angles; the playground converts its gizmo rotation to a vector.

## 4. Planned frame pipeline

```
beginFrame        -> camera UBO (binding 0)
submit(...)       -> RenderQueue (opaque list) + light list
endFrame:
  1. upload lights UBO (binding 1)
  2. ShadowPass     directional map, spot maps (Texture2DArray), point maps (CubeMapArray)
  3. ForwardPass    sorted by material, into HDR target (RGBA16F + depth texture)
  4. PostFxChain    DOF -> tonemap (HDR->LDR) -> pixelize -> vignette -> FXAA (always last)
  5. Present        blit to the host's framebuffer
```

Fixed texture units (set once per program, never collide):

| Unit | Sampler |
|---|---|
| 0–3 | material: albedo, normal, specular/roughness, metallic/ao |
| 8 | directional shadow map |
| 9 | spot shadow array |
| 10 | point shadow cube array |
| 12–13 | post fx inputs (color, depth) |

Rules for the GL layer: wrappers are move-only (no copies, no double deletes); every
GL state a pass needs is set by that pass (no leaking blend/cull/depth between passes);
GL errors are checked after each pass in debug builds (KHR_debug output where the driver has it).

## 5. Milestones

`legacy` stays runnable for comparison.

| # | Milestone | Done when |
|---|---|---|
| M0 | Skeleton: move `src/` to `legacy/`; create `renderer/` + `playground/` targets; regenerate glad for GL 4.1 core; playground opens a GLFW window and the renderer clears it | Both targets build on mac + Windows; playground shows a clear color |
| M1 | `gl/` RAII layer + `Program` with uniform cache + hot reload; indexed meshes, camera, transforms and debug panel | Cube on screen; editing a shader + reload updates it live |
| M1.5 | Validate mesh inputs and frame order, guard camera math and buffer ranges, adapt the GL loader, document GL state ownership | CPU tests pass and the cube, debug controls and shader reload still work |
| M2 | Resources: `ImageData`/`MaterialDesc`, handle pools; `AssimpImporter` in playground | Current demo scene loads, unlit textured, objects in the right place |
| M3 | Camera + lights UBOs, world-space Blinn-Phong, directional + point + spot | Lighting matches between rotated and unrotated models |
| M4 | HDR target, tonemap, PostFx chain (port FXAA, DOF, vignette, pixelize) | All four effects toggle from ImGui, FXAA last |
| M5 | Shadows: directional, spot (array), point (cube array), PCF with `textureSize` | All three light types cast shadows |
| M6 | Playground UI panels complete; delete `legacy/`; README rewrite | Feature parity with the old renderer, minus its bugs |

After M6 (backlog): normal mapping (tangents are already in `MeshData`), PBR, cascaded shadow
maps, instancing, embedded shaders, clustered/deferred lighting, GPU timers per pass.

## 6. Conventions

- Namespace `somine`; public headers under `include/somine/`, included as `<somine/Renderer.h>`.
- No `using namespace` in headers. `std::unique_ptr` for ownership; the `NEW`/`DELETE` macros stay in `legacy/`.
- Sizes passed to the renderer are framebuffer **pixels** (the HiDPI lesson).
- One class per file pair; file name = class name.
