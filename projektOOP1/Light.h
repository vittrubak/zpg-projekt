/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <memory>

#include <glm/vec3.hpp>

#include "ShaderProgram.h"
#include "TransformationComponent.h"

enum class LightType { Point = 0, Directional = 1, Spot = 2 };

class Light
{
public:
    Light(LightType type, const glm::vec3& color);

    void setAttenuation(const glm::vec3& value);
    void setPosition(const glm::vec3& value);
    void setDirection(const glm::vec3& value);
    void setCone(float inner, float outer);
    void setTransformation(std::shared_ptr<TransformationComponent> newTransformation);

    void setEnabled(bool value);
    bool isEnabled() const;

    void update(float time);
    void apply(ShaderProgram& shaderProgram, int index) const;

private:
    LightType type;
    glm::vec3 color;
    glm::vec3 attenuation = glm::vec3(1.0f, 0.0f, 0.0f); // constant, linear, quadratic
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    float innerAngle = 15.0f;
    float outerAngle = 20.0f;
    bool enabled = true;
    std::shared_ptr<TransformationComponent> transformation;
};
