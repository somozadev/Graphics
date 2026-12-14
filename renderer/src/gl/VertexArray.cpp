#include "gl/VertexArray.h"

namespace somine::gl
{
    VertexArray::VertexArray()
    {
        glGenVertexArrays(1, &m_id);
    }

    VertexArray::~VertexArray()
    {
        glDeleteVertexArrays(1, &m_id);
    }

    VertexArray::VertexArray(VertexArray&& other) noexcept : m_id(other.m_id)
    {
        other.m_id = 0;
    }

    VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteVertexArrays(1, &m_id);
            m_id = other.m_id;
            other.m_id = 0;
        }
        return *this;
    }

    void VertexArray::bind() const
    {
        glBindVertexArray(m_id);
    }

    GLuint VertexArray::id() const
    {
        return m_id;
    }

    void VertexArray::addAttribute(const Buffer& vertexBuffer, GLuint location, GLint components, GLsizei stride, std::size_t offset)
    {
        bind();
        vertexBuffer.bind();
        glEnableVertexAttribArray(location);
        glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offset));
    }

    void VertexArray::setIndexBuffer(const Buffer& indexBuffer)
    {
        bind();
        indexBuffer.bind();
    }
}
