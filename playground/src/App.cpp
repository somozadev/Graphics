#include "App.h"

#include <stdexcept>

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "geometry/Primitives.h"

App::App()
{
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // required on macOS, harmless elsewhere
#ifndef NDEBUG
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);  // lets drivers with KHR_debug report errors
#endif

    m_window = glfwCreateWindow(1280, 720, "Somine Playground", nullptr, nullptr);
    if (!m_window)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create a GL 4.1 core window");
    }
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    // The renderer works in framebuffer pixels, which differ from window points on HiDPI screens.
    int fbWidth = 0, fbHeight = 0;
    glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);

    somine::RendererDesc desc;
    desc.loadProc = reinterpret_cast<somine::GLLoadProc>(glfwGetProcAddress);
    desc.width = fbWidth;
    desc.height = fbHeight;
    desc.shaderDir = SOMINE_RENDERER_SHADER_DIR;
    m_renderer = std::make_unique<somine::Renderer>(desc);

    m_quad = m_renderer->createMesh(playground::geometry::createQuad());
    m_cube = m_renderer->createMesh(playground::geometry::createCube());

    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, onFramebufferResize);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr; // don't drop imgui.ini files around the repo
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 410");
}

App::~App()
{
    // Reverse order of creation; everything owning GL objects goes while the context is alive.
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    m_renderer.reset();
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void App::run()
{
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        int width, height;
        glfwGetFramebufferSize(m_window, &width, &height);
        if (width <= 0 || height <= 0)
        {
            continue;
        }

        const float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        somine::CameraData cameraData;

        cameraData.view = m_camera.getViewMatrix();
        cameraData.projection = m_camera.getProjectionMatrix(aspectRatio);
        cameraData.position = m_camera.position;

        m_renderer->beginFrame(cameraData);
        m_renderer->submit(m_cube, m_transform.getMatrix());
        m_renderer->endFrame();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        drawUi();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
    }
}

void App::drawUi()
{
    const somine::RendererInfo& info = m_renderer->info();
    const somine::FrameStats& stats = m_renderer->stats();
    somine::RenderSettings& settings = m_renderer->settings();

    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::Begin("Renderer");
    ImGui::Text("%s", info.device.c_str());
    ImGui::Text("OpenGL %s", info.glVersion.c_str());
    ImGui::Text("Draw calls: %u", stats.drawCalls);
    ImGui::Separator();
    ImGui::Text("Frame (renderer CPU): %.3f ms", stats.cpuFrameMs);
    ImGui::Text("App: %.1f FPS", ImGui::GetIO().Framerate);
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Camera"))
    {
        ImGui::DragFloat3("Position##Camera", &m_camera.position.x, 0.05f);
        ImGui::DragFloat3("Target##Camera", &m_camera.target.x, 0.05f);
        ImGui::DragFloat("Fov##Camera", &m_camera.fov,  1.0f,10,160);
        ImGui::DragFloat("Near plane##Camera", &m_camera.nearPlane,  0.05f, 0.01f, m_camera.farPlane - 0.01f);
        ImGui::DragFloat("Far plane##Camera", &m_camera.farPlane,   0.05f, m_camera.nearPlane + 0.01f,1000);
        if(ImGui::Button("Reset##Camera"))
        {
            m_camera = {};
        }
    }
    if (ImGui::CollapsingHeader("Render Debug", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox("Depth testing", &settings.debug.depthTest);
        ImGui::Checkbox("Face culling", &settings.debug.faceCulling);
        ImGui::Checkbox("Wireframe", &settings.debug.wireframe);
        ImGui::Checkbox("Face colors", &settings.debug.faceColors);
        if (ImGui::Button("Reset debug"))
        {
            settings.debug = {};
        }
    }
    ImGui::ColorEdit4("Clear color", &settings.clearColor.x);
    ImGui::ColorEdit4("Object color", &settings.unlitColor.x);
    if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::DragFloat3("Position", &m_transform.position.x, 0.01f);
        ImGui::DragFloat3("Rotation", &m_transform.rotation.x, 0.5f);
        ImGui::DragFloat3("Scale", &m_transform.scale.x, 0.01f, 0.01f,10.0f);
    }
    if (ImGui::Button("Reset transform"))
    {
        m_transform = {};
    }
    ImGui::Separator();
    if (ImGui::Button("Reload Shaders"))
    {
        try
        {
            m_renderer->reloadShaders();
            m_shaderReloadSuccess = true;
            m_shaderReloadMsg = "Shader reload success";
        }
        catch (const std::runtime_error& e)
        {
            m_shaderReloadSuccess = false;
            m_shaderReloadMsg = e.what();
        }
    }
    if (!m_shaderReloadMsg.empty())
    {
        const ImVec4 color = m_shaderReloadSuccess ? ImVec4(0.3f, 0.9f, 0.4f, 1.0f) : ImVec4(1.0f, 0.3f, 0.3f, 1.0f) ;
        ImGui::TextColored(color, "%s", m_shaderReloadMsg.c_str());
    }
    ImGui::End();
}

void App::onFramebufferResize(GLFWwindow* window, int width, int height)
{
    auto* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (app && app->m_renderer)
        app->m_renderer->resize(width, height); // the renderer ignores 0x0 (minimized)
}
