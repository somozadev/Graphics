#include "gl/Program.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <glm/gtc/type_ptr.hpp>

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

    GLint Program::getUniformLocation(const std::string& name)
    {
        if (auto it = m_uniformLocations.find(name); it != m_uniformLocations.end())
        {
            return it->second;
        }
            GLint newUniform = glGetUniformLocation(m_id, name.c_str());
            m_uniformLocations.emplace(name, newUniform);
            return newUniform;
    }

    Program::Program(Program&& other) noexcept : m_id(other.m_id),m_uniformLocations(std::move(other.m_uniformLocations))
    {
        other.m_id = 0;
        other.m_uniformLocations.clear();
    }

    Program& Program::operator=(Program&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteProgram(m_id);
            m_id = other.m_id;
            other.m_id = 0;
            m_uniformLocations = std::move(other.m_uniformLocations);
            other.m_uniformLocations.clear();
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

    void Program::setVec4(const std::string& name, const glm::vec4& value)
    {
        glUniform4fv(getUniformLocation(name), 1, glm::value_ptr(value));
    }

    void Program::setMat4(const std::string& name, const glm::mat4& value)
    {
        glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Program::setBool(const std::string& name, bool value)
    {
        glUniform1i(getUniformLocation(name), value ? 1 : 0);
    }
}
