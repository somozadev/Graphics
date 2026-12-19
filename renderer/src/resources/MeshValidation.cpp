#include "MeshValidation.h"
#include <stdexcept>
#include <limits>
#include <cstdint>

namespace somine
{
    void validateMeshData(const MeshData& meshData)
    {
        if (meshData.vertices.empty())
        {
            throw std::invalid_argument("MeshData must not be empty");
        }
        if (meshData.indices.empty())
        {
            throw std::invalid_argument("MeshData must not be empty");
        }
        if (meshData.indices.size() % 3 != 0)
        {
            throw std::invalid_argument("MeshData index count must be multiple of 3");
        }
        if (meshData.indices.size() > std::numeric_limits<std::int32_t>::max())
        {
            throw std::invalid_argument("MeshData indices must be smaller than std::int32_t");
        }
        for (const std::uint32_t index : meshData.indices)
        {
            if (index >= meshData.vertices.size())
                throw std::invalid_argument("MeshData indices has invalid access to geometry");
        }
    }

}