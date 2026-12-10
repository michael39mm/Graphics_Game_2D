#ifndef SHADER_H
#define SHADER_H

// ==========================================
// El Shader class (zay learnopengl w el lab 5)
// beye2ra el vertex w el fragment shader men files, ye3mel compile w link,
// w feh setters 3ashan neb3at el uniforms (setVec3, setFloat, setMat4 ...)
// ==========================================

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

// Ndawar 3al file fel folder el 7aly w el folders elly fo2eh
// 3ashan Visual Studio aw el build folder momken yeshaghal el game men makan tany
// masalan "shaders/lighting.vs" -> yegarab "shaders/..." ba3d "../shaders/..." ba3d "../../shaders/..."
// PROJECT_DIR: el CMake byeb3at makan el project (el folder elly feh main.cpp) w e7na bnebny
// fa el game yela2y el shaders w el assets men ay makan (7atta law el build folder barra el project)
#ifndef PROJECT_DIR
#define PROJECT_DIR ""
#endif

inline std::string findFile(const std::string& path)
{
    const char* prefixes[] = { "", "../", "../../", "../../../", PROJECT_DIR };

    for (int i = 0; i < 5; i++)
    {
        std::string full = std::string(prefixes[i]) + path;
        std::ifstream test(full);
        if (test.good())
            return full;
    }

    return path;
}

class Shader
{
public:
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath)
    {
        std::string vertexCode = readFile(vertexPath);
        std::string fragmentCode = readFile(fragmentPath);
        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX", vertexPath);

        unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT", fragmentPath);

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM", vertexPath);

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void use() const
    {
        glUseProgram(ID);
    }

    void setBool(const std::string& name, bool value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
    }
    void setInt(const std::string& name, int value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
    }
    void setFloat(const std::string& name, float value) const
    {
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
    }
    void setVec2(const std::string& name, const glm::vec2& value) const
    {
        glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setVec3(const std::string& name, const glm::vec3& value) const
    {
        glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setVec3(const std::string& name, float x, float y, float z) const
    {
        glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
    }
    void setVec4(const std::string& name, const glm::vec4& value) const
    {
        glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setMat4(const std::string& name, const glm::mat4& mat) const
    {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
    }

private:
    // Ne2ra el file kolo f string wa7ed
    std::string readFile(const char* path)
    {
        std::string full = findFile(path);
        std::ifstream file(full);
        if (!file.good())
        {
            std::cerr << "Could not open shader file: " << path << std::endl;
            return "";
        }

        std::stringstream stream;
        stream << file.rdbuf();
        return stream.str();
    }

    // Law fe error fel shader netba3o (zay compileShader fel lab 4)
    void checkCompileErrors(unsigned int shader, const std::string& type, const char* path)
    {
        int success;
        char infoLog[1024];

        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cerr << "Shader compile error (" << type << ", " << path << "):\n" << infoLog << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cerr << "Shader link error (" << path << "):\n" << infoLog << std::endl;
            }
        }
    }
};

#endif
