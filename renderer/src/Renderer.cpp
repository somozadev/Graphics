#include <somine/Renderer.h>

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <optional>
#include <utility>
#include <vector>
#include <cstddef>
#include <glm/gtc/matrix_transform.hpp>

#include <glad/glad.h>

#include "gl/Program.h"
#include "somine/Types.h"
#include "resources/GpuMesh.h"
#include "frame/DrawCommand.h"
#include "resources/MeshValidation.h"

namespace somine
{
    namespace
    {
        constexpr int kRequiredGLMajor = 4;
        constexpr int kRequiredGLMinor = 1;

        // GL_KHR_debug is core only in 4.3, so it exists on Windows/Linux drivers but not on macOS.
        void APIENTRY onGLDebugMessage(GLenum, GLenum type, GLuint, GLenum severity, GLsizei,
                                       const GLchar* message, const void*)
        {
            if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
                return;
            std::cerr << "[GL] " << (type == GL_DEBUG_TYPE_ERROR ? "ERROR: " : "") << message << '\n';
        }

        std::string glString(GLenum name)
        {
            const auto* text = reinterpret_cast<const char*>(glGetString(name));
            return text ? text : "";
        }

        void applyDebugSettings(const DebugSettings& settings)
        {
            if (settings.depthTest)
                glEnable(GL_DEPTH_TEST);
            else
                glDisable(GL_DEPTH_TEST);

            glDepthFunc(GL_LESS);
            glDepthMask(GL_TRUE);

            if (settings.faceCulling)
                glEnable(GL_CULL_FACE);
            else
                glDisable(GL_CULL_FACE);

            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);

            if (settings.wireframe)
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            else
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
    }

    struct Renderer::Impl
    {
        int width = 0;
        int height = 0;
        std::string shaderDir;

        RenderSettings settings;
        FrameStats stats;
        RendererInfo info;

        std::chrono::steady_clock::time_point frameStart;

        // Shared by all draws until materials arrive in M2. geometry for m1
        std::vector<GpuMesh> meshes;
        std::optional<gl::Program> unlitProgram;

        std::vector<DrawCommand> drawQueue;

        CameraData camera;

        enum class FrameState
        {
            Idle,
            Recording,
        };

        FrameState frameState = FrameState::Idle;

    };

    Renderer::Renderer(const RendererDesc& desc) : m_impl(std::make_unique<Impl>())
    {
        if (!desc.loadProc)
            throw std::invalid_argument("RendererDesc::loadProc is null");
        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(desc.loadProc)))
            throw std::runtime_error("Failed to load OpenGL functions (is a GL context current?)");
        if (GLVersion.major < kRequiredGLMajor ||
            (GLVersion.major == kRequiredGLMajor && GLVersion.minor < kRequiredGLMinor))
            throw std::runtime_error("OpenGL 4.1 core or newer is required, got " + glString(GL_VERSION));

        m_impl->width = desc.width;
        m_impl->height = desc.height;
        m_impl->shaderDir = desc.shaderDir;
        m_impl->info = {glString(GL_VENDOR), glString(GL_RENDERER), glString(GL_VERSION)};

#ifndef NDEBUG
        if (GLAD_GL_KHR_debug)
        {
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // report on the offending call, not later
            glDebugMessageCallback(onGLDebugMessage, nullptr);
        }
#endif
        reloadShaders();
    }

    Renderer::~Renderer() = default;

    MeshHandle Renderer::createMesh(const MeshData& data)
    {
        validateMeshData(data);
        m_impl->meshes.emplace_back(data);
        MeshHandle meshHandle{static_cast<std::uint32_t>(m_impl->meshes.size() - 1)};
        return meshHandle;
    }

    void Renderer::resize(int width, int height)
    {
        if (width <= 0 || height <= 0)
            return;
        m_impl->width = width;
        m_impl->height = height;
    }

    void Renderer::reloadShaders()
    {
        gl::Program tempProgram {
          m_impl->shaderDir + "/unlit.vert",
          m_impl->shaderDir + "/unlit.frag",
        };
        m_impl->unlitProgram = std::move(tempProgram);
    }

    void Renderer::beginFrame(const CameraData& camera)
    {
        if (m_impl->frameState != Impl::FrameState::Idle)
        {
            throw std::logic_error("Renderer::beginFrame: a frame is already active");
        }
        m_impl->frameStart = std::chrono::steady_clock::now();
        m_impl->stats.drawCalls = 0;
        m_impl->camera = camera;

        const glm::vec4& c = m_impl->settings.clearColor;
        glViewport(0, 0, m_impl->width, m_impl->height);
        applyDebugSettings(m_impl->settings.debug);

        glClearColor(c.r, c.g, c.b, c.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        m_impl->frameState = Impl::FrameState::Recording;
    }

    void Renderer::submit(MeshHandle mesh, const glm::mat4& model)
    {
        if (m_impl->frameState != Impl::FrameState::Recording)
        {
            throw std::logic_error("Renderer::submit: no active frame");
        }
        if(!mesh.isValid() || mesh.index >= m_impl->meshes.size())
        {
            throw std::invalid_argument("Invalid MeshHandle");
        }
        m_impl->drawQueue.push_back(DrawCommand{mesh, model});
    }

    void Renderer::endFrame()
    {
        if (m_impl->frameState != Impl::FrameState::Recording)
        {
            throw std::logic_error("Renderer::endFrame: no active frame");
        }

        struct FrameGuard
        {
            Renderer& renderer;
            ~FrameGuard()
            {
                renderer.cancelFrame();
            }
        };
        FrameGuard guard{*this};

        m_impl->unlitProgram->use();
        m_impl->unlitProgram->setVec4("u_color", m_impl->settings.unlitColor);
        m_impl->unlitProgram->setMat4("u_view",m_impl->camera.view);
        m_impl->unlitProgram->setMat4("u_projection",m_impl->camera.projection);
        m_impl->unlitProgram->setBool("u_debugFaceColors", m_impl->settings.debug.faceColors);

        for (const DrawCommand& drawCommand : m_impl->drawQueue)
        {
            m_impl->unlitProgram->setMat4("u_model", drawCommand.modelMatrix);
            m_impl->meshes[drawCommand.mesh.index].draw();
            m_impl->stats.drawCalls++;
        }

        const auto elapsed = std::chrono::steady_clock::now() - m_impl->frameStart;
        m_impl->stats.cpuFrameMs = std::chrono::duration<float, std::milli>(elapsed).count();
    }

    void Renderer::cancelFrame() noexcept
    {
        m_impl->drawQueue.clear();
        m_impl->frameState = Impl::FrameState::Idle;
    }

    RenderSettings& Renderer::settings() { return m_impl->settings; }
    const FrameStats& Renderer::stats() const { return m_impl->stats; }
    const RendererInfo& Renderer::info() const { return m_impl->info; }
}
