#pragma once
#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"

namespace playground
{
    struct Transform
    {
        glm::vec3 position{0.0f};
        glm::vec3 rotation{0.0f};
        glm::vec3 scale{1.0f};

        [[nodiscard]] glm::mat4 getMatrix() const;
    };

}
