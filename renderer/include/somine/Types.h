#pragma once

#include <cstdint>
#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace somine
{
    struct Vertex
    {
        glm::vec3 position{0,0, 0};
        glm::vec3 normal{0,0,0};
        glm::vec2 uv{0,0};
    };
    struct MeshData
    {
        std::vector<Vertex> vertices;
        std::vector<std::uint32_t> indices;
    };
}