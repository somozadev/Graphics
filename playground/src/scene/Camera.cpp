#include "scene/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace
{
    constexpr float directionEpsilon = 0.0001f;
    constexpr float parallelThreshold = 0.999f;
    constexpr float minNearPlane = 0.01f;
    constexpr float minPlaneSeparation = 0.01f;

    void normalizeOrFallback(glm::vec3& cameraVec, const glm::vec3 resetVec)
    {
        if (glm::length(cameraVec) < directionEpsilon)
        {
            cameraVec = resetVec;
        }
        cameraVec = glm::normalize(cameraVec);
    }
}
namespace playground
{
    glm::mat4 Camera::getViewMatrix() const
    {
        glm::vec3 forward = target - position;
        normalizeOrFallback(forward, {0.0f, 0.0f, -1.0f});
        glm::vec3 safeUp = up;
        normalizeOrFallback(safeUp, {0.0f, 1.0f, 0.0f});

        if (glm::abs(glm::dot(forward, safeUp)) > parallelThreshold)
        {
            if (glm::abs(forward.y) > parallelThreshold)
                safeUp = {1.0f, 0.0f, 0.0f};
            else
                safeUp = {0.0f, 1.0f, 0.0f};
        }

        return glm::lookAt(position, position + forward, safeUp);
    }

    glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const
    {
        const float safeFov = glm::clamp(fov, 1.0f, 179.f);
        const float safeAspectRatio = aspectRatio <= 0.0f ? 1.0f : aspectRatio;
        const float safeNearPlane = glm::max(nearPlane, minNearPlane);
        const float safeFarPlane = glm::max(farPlane, safeNearPlane + minPlaneSeparation);
        return glm::perspective(glm::radians(safeFov), safeAspectRatio, safeNearPlane, safeFarPlane);
    }

}
