# The original renderer, kept building for side-by-side comparison while the new
# renderer is written. Deleted at milestone M6 (see docs/RENDERER_DESIGN.md).
find_package(OpenGL REQUIRED)

file(GLOB_RECURSE LEGACY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)
add_executable(legacy ${LEGACY_SOURCES})

# Includes are written relative to legacy/: #include "scene/Camera.h"
target_include_directories(legacy PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(legacy PRIVATE glfw assimp glad glm stb imgui OpenGL::GL)

# Paths in the code are relative to the repo root ("legacy/shaders/...",
# "playground/assets/..."); main() switches the working directory there.
target_compile_definitions(legacy PRIVATE SOMINE_ROOT_DIR="${PROJECT_SOURCE_DIR}")

if(APPLE)
    target_compile_definitions(legacy PRIVATE GL_SILENCE_DEPRECATION)
endif()
if(MSVC)
    target_compile_options(legacy PRIVATE /W3 /utf-8)
endif()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${LEGACY_SOURCES})
