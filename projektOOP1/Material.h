/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glm/vec3.hpp>

#include "ShaderProgram.h"

class Material
{
public:
    Material(const glm::vec3& color, float shininess = 32.0f, float ambientStrength = 0.1f);

    void apply(ShaderProgram& shaderProgram) const;

private:
    glm::vec3 color;
    float shininess;
    float ambientStrength;
};
