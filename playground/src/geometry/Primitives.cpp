#include "Primitives.h"

namespace playground::geometry
{
    somine::MeshData createQuad()
    {
        somine::MeshData mesh;
        mesh.vertices = {
            {{-0.5f, -0.5f, 0.0f}}, // 0
            {{ 0.5f, -0.5f, 0.0f}}, // 1
            {{ 0.5f,  0.5f, 0.0f}}, // 2
            {{-0.5f, 0.5f, 0.0f}},  // 3
            };
        mesh.indices = {0,1,2,0,2,3};
        return mesh;
    }

    somine::MeshData createCube()
    {
        somine::MeshData mesh;
        mesh.vertices = {
        {{-0.5f, -0.5f, 0.5f}},
        {{0.5f, -0.5f, 0.5f}},
        {{0.5f, 0.5f, 0.5f}},
        {{-0.5f, 0.5f, 0.5f}},
        {{-0.5f, -0.5f, -0.5f}},
        {{0.5f, -0.5f, -0.5f}},
        {{0.5f, 0.5f, -0.5f}},
        {{-0.5f, 0.5f, -0.5f}},
        };
        mesh.indices = {
            // Front (+Z)
            0, 1, 2,
            2, 3, 0,

            // Back (-Z)
            5, 4, 7,
            7, 6, 5,

            // Right (+X)
            1, 5, 6,
            6, 2, 1,

            // Left (-X)
            4, 0, 3,
            3, 7, 4,

            // Top (+Y)
            3, 2, 6,
            6, 7, 3,

            // Bottom (-Y)
            5, 1, 0,
            0, 4, 5,
        };

        return mesh;
    }

}
