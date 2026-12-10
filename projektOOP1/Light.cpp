/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Light.h"

#include <cmath>
#include <string>
#include <glm/vec4.hpp>
#include <glm/trigonometric.hpp>

Light::Light(LightType type, const glm::vec3& color)
    : type(type), color(color)
{
}

void Light::setAttenuation(const glm::vec3& value)
{
    attenuation = value;
}

void Light::setPosition(const glm::vec3& value)
{
    position = value;
}

void Light::setDirection(const glm::vec3& value)
{
    direction = value;
}

void Light::setCone(float inner, float outer)
{
    innerAngle = inner;
    outerAngle = outer;
}

void Light::setTransformation(std::shared_ptr<TransformationComponent> newTransformation)
{
    transformation = newTransformation;
}

void Light::setEnabled(bool value)
{
    enabled = value;
}

bool Light::isEnabled() const
{
    return enabled;
}

void Light::update(float time)
{
    if (transformation)
    {
        transformation->update(time);
        position = glm::vec3(transformation->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)); // z transform M 
    }
}

void Light::apply(ShaderProgram& shaderProgram, int index) const
{
    std::string name = "lights[" + std::to_string(index) + "].";
    shaderProgram.setUniform(name + "type", (int)type);
    shaderProgram.setUniform(name + "position", position);
    shaderProgram.setUniform(name + "direction", direction);
    shaderProgram.setUniform(name + "color", enabled ? color : glm::vec3(0.0f));
    shaderProgram.setUniform(name + "attenuation", attenuation);
    shaderProgram.setUniform(name + "alpha", std::cos(glm::radians(outerAngle)));
    shaderProgram.setUniform(name + "beta", std::cos(glm::radians(innerAngle)));
}
