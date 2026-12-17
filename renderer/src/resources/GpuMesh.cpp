#include "resources/GpuMesh.h"

#include <cstddef>


namespace somine
{
    GpuMesh::GpuMesh(const MeshData& data)
        : m_vbo(GL_ARRAY_BUFFER, data.vertices.size() * sizeof(Vertex), data.vertices.data(), GL_STATIC_DRAW),
        m_indexCount(static_cast<GLsizei>(data.indices.size()))
    {
        m_vao.addAttribute(m_vbo, 0, 3, sizeof(Vertex), offsetof(Vertex, position));
        m_ebo.emplace(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(std::uint32_t), data.indices.data(), GL_STATIC_DRAW);
        m_vao.setIndexBuffer(*m_ebo);
    }

    void GpuMesh::draw() const
    {
        m_vao.bind();
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    }
}
