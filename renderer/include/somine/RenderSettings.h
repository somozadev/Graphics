#pragma once
#include <cstdint>
#include <glm/vec4.hpp>

namespace somine
{
    // Everything the host (playground UI, engine editor...) may tweak at runtime.
    // Grows with each milestone: post fx toggles (M4), shadow resolution (M5), debug views...
    struct RenderSettings
    {
        glm::vec4 clearColor{0.1f, 0.05f, 0.1f, 1.0f};
        glm::vec4 triangleColor{0.2f, 0.8f, 0.4f, 1.0f}; //temp
    };

    // Read-only numbers about the last finished frame.
    struct FrameStats
    {
        float cpuFrameMs = 0.0f; // time between beginFrame() and endFrame()
        std::uint32_t drawCalls = 0;
    };
}
