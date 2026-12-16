#include "gl/Program.h"

#include <fstream>
#include <sstream>
#include <stdexcept>


namespace somine::gl
{
    namespace
    {
        std::string readFile(const std::string& filePath)
        {
            std::ifstream file(filePath);
            if (!file)
            {
                throw std::runtime_error("Could not open file: " + filePath);
            }
            std::stringstream stream;
            stream << file.rdbuf();
            return stream.str();
        }

        GLuint compileStage(const GLenum type, const std::string& source, const std::string& path)
        {
            const GLuint shader = glCreateShader(type);
            if (shader == 0)
            {
                throw std::runtime_error("Could not compile shader: " + path);
            }
            const GLchar* code = source.c_str();
            glShaderSource(shader, 1, &code, nullptr);
            glCompileShader(shader);

            GLint compiled = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
            if (compiled != GL_TRUE)
            {
                GLchar log[1024]{};
                glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
                glDeleteShader(shader);
                throw std::runtime_error("Shader compilation failed: " + path + "\n" + log);
            }
            return shader;
        }
    }

    Program::Program(const std::string& vertexPath, const std::string& fragmentPath)
    {
        GLuint vertex = compileStage(GL_VERTEX_SHADER, readFile(vertexPath), vertexPath);
        GLuint fragment = 0;
        try
        {
            fragment = compileStage(GL_FRAGMENT_SHADER, readFile(fragmentPath), fragmentPath);
        }
        catch (...)
        {
            glDeleteShader(vertex);
            throw;
        }

        m_id = glCreateProgram();
        if (m_id == 0)
        {
            glDeleteShader(vertex);
            glDeleteShader(fragment);
            throw std::runtime_error("Could not create a new program");
        }
        glAttachShader(m_id, vertex);
        glAttachShader(m_id, fragment);
        glLinkProgram(m_id);

        glDetachShader(m_id, vertex);
        glDetachShader(m_id, fragment);
        glDeleteShader(vertex);
        glDeleteShader(fragment);

        GLint linked = GL_FALSE;
        glGetProgramiv(m_id, GL_LINK_STATUS, &linked);
        if (linked != GL_TRUE)
        {
            GLchar log[1024]{};
            glGetProgramInfoLog(m_id, 1024, nullptr, log);
            glDeleteProgram(m_id);
            throw std::runtime_error("Program linking failed: " + std::string(log));
        }
    }

    Program::Program(Program&& other) noexcept : m_id(other.m_id)
    {
        other.m_id = 0;
    }

    Program& Program::operator=(Program&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteProgram(m_id);
            m_id = other.m_id;
            other.m_id = 0;
        }
        return *this;
    }

    void Program::use() const
    {
        glUseProgram(m_id);
    }

    Program::~Program()
    {
        glDeleteProgram(m_id);
    }
}
