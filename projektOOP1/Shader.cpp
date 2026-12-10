/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Shader.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <cstdlib>

Shader::Shader(GLenum shaderType, const std::string& shaderFile)
{
    shaderId = glCreateShader(shaderType);

    if (shaderId == 0)
    {
        std::cout << "Unable to create shader" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::ifstream file(shaderFile);
    if (!file.is_open())
    {
        std::cout << "Unable to open file " << shaderFile << std::endl;
        glDeleteShader(shaderId);
        exit(-1);
    }
    std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    const char* source = shaderCode.c_str();
    glShaderSource(shaderId, 1, &source, nullptr);

    glCompileShader(shaderId);

    GLint success;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[1024];
        glGetShaderInfoLog(shaderId, sizeof(infoLog), nullptr, infoLog);
        std::cout << "Shader failed:\n" << infoLog << std::endl;
        glDeleteShader(shaderId);
        exit(1);
    }
}

Shader::~Shader()
{
    glDeleteShader(shaderId);
}

GLuint Shader::getId() const
{
    return shaderId;
}


