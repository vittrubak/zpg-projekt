/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <string>

#include <glad/gl.h>

class CubeMap
{
public:
    explicit CubeMap(const std::string& folder);
    ~CubeMap();

    CubeMap(const CubeMap&) = delete;
    CubeMap& operator=(const CubeMap&) = delete;

    void bind(GLuint unit) const;

private:
    GLuint id;
};
