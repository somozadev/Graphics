#include "scene/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace playground
{
    glm::mat4 Camera::getViewMatrix() const
    {
        return glm::lookAt(position, target, up);
    }

    glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const
    {
        return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
    }

}
