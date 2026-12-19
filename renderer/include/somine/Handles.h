#pragma once

#include <cstdint>
#include <limits>

namespace somine
{
    struct MeshHandle
    {
        static constexpr std::uint32_t InvalidIndex = std::numeric_limits<std::uint32_t>::max();
        std::uint32_t index = InvalidIndex;

        [[nodiscard]] bool isValid() const
        {
            return index != InvalidIndex;
        }
    };
}