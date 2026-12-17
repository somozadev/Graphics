#pragma once

#include <optional>
#include "somine/Types.h"

#include "gl/Buffer.h"
#include "gl/VertexArray.h"

namespace somine
{
    class GpuMesh
    {
    public:
        explicit GpuMesh(const MeshData& data);
        void draw() const;
    private:
        gl::Buffer m_vbo;
        gl::VertexArray m_vao;
        std::optional<gl::Buffer> m_ebo;
        GLsizei m_indexCount = 0;
    };
}