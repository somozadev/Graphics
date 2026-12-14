#pragma once
#include <cstddef>
#include <glad/glad.h>

namespace somine::gl
{
    class Buffer
    {
    public:
        //target (type of buffer)
        //size (amount of bytes to copy)
        //data (pointer to data in RAM)
        //usage (GL_STATIC_DRAW or GL_DYNAMIC_DRAW)
        Buffer(GLenum target, std::size_t size, const void* data, GLenum usage);
        ~Buffer();

        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        Buffer(Buffer&& other) noexcept;
        Buffer& operator=(Buffer&& other) noexcept;

        void bind() const;
        void bindBase(GLuint index) const;
        void update(std::size_t offset, std::size_t size, const void* data);
        GLuint id() const { return m_id; }

    private:
        GLenum m_target = 0;
        GLuint m_id = 0;
        std::size_t m_size = 0;
    };
}
