cmake_minimum_required(VERSION 3.22)
project(Somine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(external)     # third-party libs (glfw, assimp, glad, glm, imgui, stb)
add_subdirectory(renderer)     # somine_renderer: the library
add_subdirectory(playground)   # playground: test app driving the renderer
add_subdirectory(legacy)       # legacy: the old renderer, for comparison until M6

add_custom_target(run
    COMMAND $<TARGET_FILE:playground>
    DEPENDS playground
    USES_TERMINAL
    COMMENT "Running playground"
)
add_custom_target(run-legacy
    COMMAND $<TARGET_FILE:legacy>
    DEPENDS legacy
    USES_TERMINAL
    COMMENT "Running legacy renderer"
)
