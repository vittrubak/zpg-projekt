/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glad/gl.h>
#include <string>

class Shader
{
public:
    Shader(GLenum shaderType, const std::string& shaderFile);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    GLuint getId() const;

private:
    GLuint shaderId;
};
