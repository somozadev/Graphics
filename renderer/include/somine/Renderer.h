#pragma once
#include <memory>
#include <string>

#include <glm/mat4x4.hpp>
#include <somine/RenderSettings.h>
#include <somine/Types.h>
#include <somine/Handles.h>

namespace somine
{
    // Signature of the host's GL function loader, e.g. glfwGetProcAddress or SDL_GL_GetProcAddress.
    using GLLoadProc = void* (*)(const char* name);

    struct RendererDesc
    {
        GLLoadProc loadProc = nullptr; // the host owns the window and the GL context; the renderer only loads functions
        int width = 0;                 // framebuffer size in PIXELS (not window points: HiDPI!)
        int height = 0;
        std::string shaderDir;         // folder with the renderer's shaders (until they are embedded at build time)
    };

    struct RendererInfo
    {
        std::string vendor;
        std::string device;
        std::string glVersion;
    };

    // Public entry point of the renderer library. This header and the ones it includes are
    // everything an engine sees: no GL types, no window, no file formats.
    //
    // Per frame:   beginFrame(camera)  ->  submit(mesh, model) zero or more times  ->  endFrame()
    class Renderer
    {
    public:
        explicit Renderer(const RendererDesc& desc); // requires a current GL 4.1+ core context; throws on failure
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        [[nodiscard]] MeshHandle createMesh(const MeshData& data);
        void resize(int width, int height); // pixels; 0x0 (minimized) is ignored
        void reloadShaders();
        void beginFrame(const CameraData& camera);
        void submit(MeshHandle mesh, const glm::mat4& modelMatrix);
        void endFrame();   // draws to the bound framebuffer. The host swaps buffers.
        void cancelFrame() noexcept;

        RenderSettings& settings();
        const FrameStats& stats() const;
        const RendererInfo& info() const;

    private:
        struct Impl; // keeps GL and all internals out of the public headers
        std::unique_ptr<Impl> m_impl;
    };
}
