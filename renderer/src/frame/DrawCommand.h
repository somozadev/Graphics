#pragma once

#include <glm/mat4x4.hpp>
#include <somine/Handles.h>

namespace somine
{
    struct DrawCommand
    {
        MeshHandle mesh;
        glm::mat4 modelMatrix{1.0f};
    };
}