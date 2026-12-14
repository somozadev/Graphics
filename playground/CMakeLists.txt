# playground: test app for the renderer. Owns the window, input, UI and asset
# importing, and drives somine_renderer the way an engine would.
file(GLOB_RECURSE PLAYGROUND_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)
add_executable(playground ${PLAYGROUND_SOURCES})

target_include_directories(playground PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(playground PRIVATE somine::renderer glfw imgui)   # M2: + assimp, stb

target_compile_definitions(playground PRIVATE
    PLAYGROUND_ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")

if(APPLE)
    target_compile_definitions(playground PRIVATE GL_SILENCE_DEPRECATION)
endif()
if(MSVC)
    target_compile_options(playground PRIVATE /W4 /utf-8)
    set_property(DIRECTORY "${PROJECT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT playground)
else()
    target_compile_options(playground PRIVATE -Wall -Wextra)
endif()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${PLAYGROUND_SOURCES})
