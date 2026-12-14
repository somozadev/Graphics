#include <filesystem>
#include <iostream>

#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include "ui/ImguiHandler.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "renderer/Renderer.h"
#include "core/Window.h"
#include "core/Macros.h"

int main()
{
    std::filesystem::current_path(SOMINE_ROOT_DIR); // paths like "legacy/shaders/..." are relative to the repo root
    ENABLE_MEMORY_LEAK_DETECTION();
    std::cout << "C++ version: " << __cplusplus << std::endl;

    Window* window = NEW(Window, 640, 360, "Somine Renderer");
    Renderer* renderer = nullptr;
    try
    {
        renderer = NEW(Renderer, window);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal: " << e.what() << std::endl;
        DELETE(window, Window);
        return 1;
    }

    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window->getGLFWWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 330");

    glfwSwapInterval(0);
    while (!window->shouldClose())
    {
        window->pollEvents();
        renderer->update();
        window->swapBuffers();
    }

    // Tear down in reverse order of creation: everything that owns GL objects goes
    // while the context still exists; the Window destructor terminates GLFW last.
    ImguiHandler::endWindow(); // ImGui backends + context shutdown
    DELETE(renderer, Renderer);
    DELETE(window, Window);
    return 0;
}
