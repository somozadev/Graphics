#pragma once
#include <cstdint>
#include <glm/vec4.hpp>

namespace somine
{
    struct DebugSettings
    {
        bool depthTest = true;
        bool faceCulling = true;
        bool wireframe = false;
        bool faceColors = false;
    };
    // Everything the host (playground UI, engine editor...) may tweak at runtime.
    // Grows with each milestone: post fx toggles (M4), shadow resolution (M5), debug views...
    struct RenderSettings
    {
        glm::vec4 clearColor{0.1f, 0.05f, 0.1f, 1.0f};
        glm::vec4 unlitColor{0.2f, 0.8f, 0.4f, 1.0f}; // Shared by all draws until materials arrive in M2.
        DebugSettings debug;
    };

    // Read-only numbers about the last finished frame.
    struct FrameStats
    {
        float cpuFrameMs = 0.0f; // time between beginFrame() and endFrame()
        std::uint32_t drawCalls = 0;
    };
}
