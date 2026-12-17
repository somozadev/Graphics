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

        //temp geometry for m1
        std::optional<GpuMesh> triangleMesh;
        std::optional<gl::Program> triangleProgram;

        std::vector<DrawCommand> drawQueue;

        CameraData camera;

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
        MeshData triangle;
        triangle.vertices = {
        {{-0.5f, -0.5f, 0.0f}}, // 0
        {{ 0.5f, -0.5f, 0.0f}}, // 1
        {{ 0.5f,  0.5f, 0.0f}}, // 2
        {{-0.5f, 0.5f, 0.0f}},  // 3
        };
        triangle.indices = {0,1,2,0,2,3};

        m_impl->triangleMesh.emplace(triangle);
    }

    Renderer::~Renderer() = default;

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
          m_impl->shaderDir + "/triangle.vert",
          m_impl->shaderDir + "/triangle.frag",
        };
        m_impl->triangleProgram = std::move(tempProgram);
    }

    void Renderer::beginFrame(const CameraData& camera)
    {
        m_impl->frameStart = std::chrono::steady_clock::now();
        m_impl->stats.drawCalls = 0;
        m_impl->drawQueue.clear();
        m_impl->camera = camera;

        const glm::vec4& c = m_impl->settings.clearColor;
        glViewport(0, 0, m_impl->width, m_impl->height);
        glClearColor(c.r, c.g, c.b, c.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::submit(const glm::mat4& model)
    {
        m_impl->drawQueue.push_back(DrawCommand{model});
    }

    void Renderer::endFrame()
    {

        m_impl->triangleProgram->use();
        m_impl->triangleProgram->setV4("u_color", m_impl->settings.triangleColor);
        m_impl->triangleProgram->setMat4("u_view",m_impl->camera.view);
        m_impl->triangleProgram->setMat4("u_projection",m_impl->camera.projection);

        for (const DrawCommand& drawCommand : m_impl->drawQueue)
        {
            m_impl->triangleProgram->setMat4("u_model", drawCommand.modelMatrix);
            m_impl->triangleMesh->draw();
            m_impl->stats.drawCalls++;
        }

        const auto elapsed = std::chrono::steady_clock::now() - m_impl->frameStart;
        m_impl->stats.cpuFrameMs = std::chrono::duration<float, std::milli>(elapsed).count();
    }

    RenderSettings& Renderer::settings() { return m_impl->settings; }
    const FrameStats& Renderer::stats() const { return m_impl->stats; }
    const RendererInfo& Renderer::info() const { return m_impl->info; }
}
