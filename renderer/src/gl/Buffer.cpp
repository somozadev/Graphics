#include "gl/Buffer.h"
#include <utility>
#include <cassert>

namespace somine::gl
{
    Buffer::Buffer(GLenum target, size_t size, const void* data, GLenum usage) : m_target(target), m_size(size)
    {
        glGenBuffers(1, &m_id);
        glBindBuffer(m_target, m_id);
        glBufferData(m_target, static_cast<GLsizeiptr>(size), data, usage);
    }

    Buffer::Buffer(Buffer&& other) noexcept : m_target(other.m_target) , m_id(other.m_id), m_size(other.m_size)
    {
        other.m_id = 0;
    }
    Buffer& Buffer::operator=(Buffer&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteBuffers(1, &m_id);
            m_target = other.m_target;
            m_id = other.m_id;
            m_size = other.m_size;
            other.m_id = 0;
        }
        return *this;
    }

    void Buffer::bind() const
    {
        glBindBuffer(m_target, m_id);
    }

    void Buffer::bindBase(GLuint index) const
    {
        glBindBufferBase(m_target, index, m_id);
    }

    void Buffer::update(std::size_t offset, std::size_t size, const void* data)
    {
        assert(offset + size <= m_size && "Buffer::update out of bounds");
        bind();
        glBufferSubData(m_target, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(size), data);

    }

    Buffer::~Buffer()
    {
        glDeleteBuffers(1, &m_id);
    }

}
