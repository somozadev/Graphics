find_package(OpenGL REQUIRED)

file(GLOB_RECURSE SOMINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)
add_executable(Somine ${SOMINE_SOURCES})

# Includes are written relative to src/: #include "scene/Camera.h"
target_include_directories(Somine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Somine PRIVATE glfw assimp glad glm stb imgui OpenGL::GL)

# Resource paths in the code are relative ("resources/..."). main() switches the
# working directory to the repo root, so the program runs correctly from any
# IDE or terminal without configuring a working directory.
target_compile_definitions(Somine PRIVATE SOMINE_ROOT_DIR="${PROJECT_SOURCE_DIR}")

if(APPLE)
    target_compile_definitions(Somine PRIVATE GL_SILENCE_DEPRECATION)
endif()
if(MSVC)
    target_compile_options(Somine PRIVATE /W3 /utf-8)
    set_property(DIRECTORY "${PROJECT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT Somine)
endif()

# Mirror the folder layout in IDEs that show "source groups" (Visual Studio).
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${SOMINE_SOURCES})
