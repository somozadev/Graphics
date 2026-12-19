#pragma once
#include <memory>
#include <string>

#include <somine/Renderer.h>

#include "scene/Transform.h"
#include "scene/Camera.h"

struct GLFWwindow;

// The playground application: owns the window, the GL context, input and the debug UI,
// and drives the renderer exactly like a future engine would.
class App
{
public:
    App();
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    void run();

private:
    void drawUi();
    static void onFramebufferResize(GLFWwindow* window, int width, int height);

    GLFWwindow* m_window = nullptr;
    std::unique_ptr<somine::Renderer> m_renderer;
    playground::Transform m_transform;
    somine::MeshHandle m_cube;
    somine::MeshHandle m_quad;
    playground::Camera m_camera;
    std::string m_shaderReloadMsg;
    bool m_shaderReloadSuccess = false;
};
