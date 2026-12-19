#pragma once
#include <string>
#include <glad/glad.h>
#include <unordered_map>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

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
        [[nodiscard]] GLuint id() const { return m_id; }

        void setVec4(const std::string& name, const glm::vec4& value);
        void setMat4(const std::string& name, const glm::mat4& value);
        void setBool(const std::string& name, bool value);
    private:
        GLint getUniformLocation(const std::string& name);
    private:
        GLuint m_id = 0;
        std::unordered_map<std::string, GLint> m_uniformLocations;
    };
}