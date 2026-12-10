/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <string>

#include <glad/gl.h>

class Texture
{
public:
    explicit Texture(const std::string& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(GLuint unit) const;

private:
    GLuint id;
};
