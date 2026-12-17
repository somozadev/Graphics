#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

namespace playground
{
    struct Camera
    {
        glm::vec3 position{0.0f, 0.0f, 3.0f};
        glm::vec3 target{0.0f, 0.0f, 0.0f};
        glm::vec3 up{0.0f, 1.0f, 0.0f};

        float fov = 60.0f;
        float nearPlane = 0.1f;
        float farPlane = 100.0f;

        [[nodiscard]] glm::mat4 getViewMatrix() const;
        [[nodiscard]] glm::mat4 getProjectionMatrix(float aspectRatio) const;
    };
} // playground