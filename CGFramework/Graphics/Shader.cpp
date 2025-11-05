#include "../pch.h"
#include "Shader.h"
#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

namespace CG {

    Shader::Shader()
        : m_ProgramID(0)
    {
    }

    Shader::~Shader() {
        if (m_ProgramID != 0) {
            glDeleteProgram(m_ProgramID);
        }
    }

    bool Shader::LoadFromFile(const std::string& vertexPath,
                               const std::string& fragmentPath,
                               const std::string& geometryPath)
    {
        std::string vertexSource = ReadFile(vertexPath);
        std::string fragmentSource = ReadFile(fragmentPath);
        std::string geometrySource;

        if (!geometryPath.empty()) {
            geometrySource = ReadFile(geometryPath);
        }

        if (vertexSource.empty() || fragmentSource.empty()) {
            std::cerr << "Failed to read shader files" << std::endl;
            return false;
        }

        return LoadFromSource(vertexSource, fragmentSource, geometrySource);
    }

    bool Shader::LoadFromSource(const std::string& vertexSource,
                                 const std::string& fragmentSource,
                                 const std::string& geometrySource)
    {
        // 버텍스 셰이더 컴파일
        uint32_t vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
        if (vertexShader == 0) {
            return false;
        }

        // 프래그먼트 셰이더 컴파일
        uint32_t fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);
        if (fragmentShader == 0) {
            glDeleteShader(vertexShader);
            return false;
        }

        // 지오메트리 셰이더 컴파일 (선택적)
        uint32_t geometryShader = 0;
        if (!geometrySource.empty()) {
            geometryShader = CompileShader(GL_GEOMETRY_SHADER, geometrySource);
            if (geometryShader == 0) {
                glDeleteShader(vertexShader);
                glDeleteShader(fragmentShader);
                return false;
            }
        }

        // 프로그램 링크
        bool success = LinkProgram(vertexShader, fragmentShader, geometryShader);

        // 셰이더 객체 삭제 (프로그램에 링크되었으므로)
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        if (geometryShader != 0) {
            glDeleteShader(geometryShader);
        }

        return success;
    }

    void Shader::Bind() const {
        glUseProgram(m_ProgramID);
    }

    void Shader::Unbind() const {
        glUseProgram(0);
    }

    void Shader::SetInt(const std::string& name, int value) {
        glUniform1i(GetUniformLocation(name), value);
    }

    void Shader::SetFloat(const std::string& name, float value) {
        glUniform1f(GetUniformLocation(name), value);
    }

    void Shader::SetVec2(const std::string& name, const glm::vec2& value) {
        glUniform2fv(GetUniformLocation(name), 1, glm::value_ptr(value));
    }

    void Shader::SetVec3(const std::string& name, const glm::vec3& value) {
        glUniform3fv(GetUniformLocation(name), 1, glm::value_ptr(value));
    }

    void Shader::SetVec4(const std::string& name, const glm::vec4& value) {
        glUniform4fv(GetUniformLocation(name), 1, glm::value_ptr(value));
    }

    void Shader::SetMat3(const std::string& name, const glm::mat3& value) {
        glUniformMatrix3fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Shader::SetMat4(const std::string& name, const glm::mat4& value) {
        glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Shader::SetBool(const std::string& name, bool value) {
        glUniform1i(GetUniformLocation(name), value ? 1 : 0);
    }

    uint32_t Shader::CompileShader(uint32_t type, const std::string& source) {
        uint32_t shader = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        // 컴파일 에러 체크
        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    bool Shader::LinkProgram(uint32_t vertexShader, uint32_t fragmentShader, uint32_t geometryShader) {
        m_ProgramID = glCreateProgram();
        glAttachShader(m_ProgramID, vertexShader);
        glAttachShader(m_ProgramID, fragmentShader);
        if (geometryShader != 0) {
            glAttachShader(m_ProgramID, geometryShader);
        }
        glLinkProgram(m_ProgramID);

        // 링크 에러 체크
        int success;
        glGetProgramiv(m_ProgramID, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(m_ProgramID, 512, nullptr, infoLog);
            std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
            glDeleteProgram(m_ProgramID);
            m_ProgramID = 0;
            return false;
        }

        return true;
    }

    int Shader::GetUniformLocation(const std::string& name) {
        // 캐시에서 찾기
        if (m_UniformLocationCache.find(name) != m_UniformLocationCache.end()) {
            return m_UniformLocationCache[name];
        }

        // 캐시에 없으면 OpenGL에서 가져오기
        int location = glGetUniformLocation(m_ProgramID, name.c_str());
        if (location == -1) {
            std::cerr << "Warning: Uniform '" << name << "' not found in shader" << std::endl;
        }
        m_UniformLocationCache[name] = location;
        return location;
    }

    std::string Shader::ReadFile(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << filepath << std::endl;
            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
}
