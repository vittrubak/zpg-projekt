/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Material.h"

Material::Material(const glm::vec3& color, float shininess, float ambientStrength)
    : color(color), shininess(shininess), ambientStrength(ambientStrength)
{
}

void Material::apply(ShaderProgram& shaderProgram) const
{
    shaderProgram.setUniform("objectColor", color);
    shaderProgram.setUniform("shininess", shininess);
    shaderProgram.setUniform("ambientStrength", ambientStrength);
}
