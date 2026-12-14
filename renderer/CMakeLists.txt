# somine_renderer: the renderer library. Public API lives in include/somine/,
# everything under src/ is private. Depends only on glad (private) and glm (public).
file(GLOB_RECURSE RENDERER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)
add_library(somine_renderer STATIC ${RENDERER_SOURCES})
add_library(somine::renderer ALIAS somine_renderer)

target_include_directories(somine_renderer
    PUBLIC  "${CMAKE_CURRENT_SOURCE_DIR}/include"   # <somine/Renderer.h>
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"       # internal: "gl/Buffer.h", "passes/..."
)
target_link_libraries(somine_renderer
    PUBLIC  glm     # glm types appear in the public API
    PRIVATE glad    # GL never leaks into the public headers
)

# Default location of the renderer's shaders, available to hosts so they can fill
# RendererDesc::shaderDir. Goes away once shaders are embedded in the library.
target_compile_definitions(somine_renderer PUBLIC
    SOMINE_RENDERER_SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders")

if(APPLE)
    target_compile_definitions(somine_renderer PRIVATE GL_SILENCE_DEPRECATION)
endif()
if(MSVC)
    target_compile_options(somine_renderer PRIVATE /W4 /utf-8)
else()
    target_compile_options(somine_renderer PRIVATE -Wall -Wextra)
endif()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${RENDERER_SOURCES})
