#pragma once
#include <string>
#include <glad/glad.h>

namespace somine::gl
{
    class Program
    {
    public:
        Program(const std::string& vertexPath, const std::string& fragmentPath);
        ~Program();
        Program(const Program&) = delete;
        Program& operator=(const Program&) = delete;

        Program(Program&& other) noexcept;
        Program& operator=(Program&& other) noexcept;

        void use() const;
        GLuint id() const { return m_id; }
    private:
        GLuint m_id = 0;

    };
}