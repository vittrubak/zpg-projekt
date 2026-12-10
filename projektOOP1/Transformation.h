/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include "ShaderProgram.h"
#include "TransformationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
class Transformation : public TransformationComponent
{
public:
    Transformation();

    void add(std::shared_ptr<TransformationComponent> tc);

    glm::mat4 getMatrix() const override;

    void update(float time) override;

    void rotate(float delta);
    float getAngle() const;

    void setSize(float newSize);
    void resize(float factor);
    float getSize() const;

    void setPosition(const glm::vec3& newPosition);
    void move(const glm::vec3& delta);
    glm::vec3 getPosition() const;

    void setModelMatrix(glm::mat4 _modelMatrix);
    void apply(ShaderProgram& shaderProgram) const;
    void applyM4(ShaderProgram& shaderProgram) const;

private:
    std::vector<std::shared_ptr<TransformationComponent>> children;
    glm::mat4 modelMatrix;
    float angle;
    float size;
    glm::vec3 position;
};
