#pragma once

#include <glm/mat4x4.hpp>

namespace somine
{
    struct DrawCommand
    {
        glm::mat4 modelMatrix{1.0f};
    };
}