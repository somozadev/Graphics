#pragma once
#include "gl/Buffer.h"

namespace somine::gl
{
    class VertexArray
    {
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        VertexArray(VertexArray&& other) noexcept;
        VertexArray& operator=(VertexArray&& other) noexcept;

        void bind() const;
        GLuint id() const;

        void addAttribute(const Buffer& vertexBuffer, GLuint location, GLint components, GLsizei stride, std::size_t offset);
        void setIndexBuffer(const Buffer& indexBuffer);

    private:
        GLuint m_id  = 0;
    };
}
