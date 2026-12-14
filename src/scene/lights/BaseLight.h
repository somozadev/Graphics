#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/detail/type_vec3.hpp>

#include "scene/primitives/SpherePrimitive.h"

class BaseLight : public SpherePrimitive
{
public:
    BaseLight();
    void draw() override;
    void draw(const Shader* shader) override;
    void setShaderRef(const Shader* shader) override;
    glm::vec3 m_color;
    float m_ambient_intensity {1.0f};
    float m_diffuse_intensity{1.0f};

};
