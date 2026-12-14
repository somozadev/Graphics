cmake_minimum_required(VERSION 3.22)
project(Somine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(external)   # third-party libs (glfw, assimp, glad, glm, imgui, stb)
add_subdirectory(src)        # the engine itself

add_custom_target(run
    COMMAND $<TARGET_FILE:Somine>
    DEPENDS Somine
    USES_TERMINAL
    COMMENT "Running Somine"
)
