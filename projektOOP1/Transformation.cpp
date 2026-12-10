/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Transformation.h"

Transformation::Transformation()
    : angle(0.0f), size(0.6f), position(0.0f, 0.0f, 0.0f)
{
}

void Transformation::rotate(float delta)
{
    angle += delta;
}

float Transformation::getAngle() const
{
    return angle;
}

void Transformation::setSize(float newSize)
{
    size = newSize;
}

void Transformation::resize(float factor)
{
    size *= factor;
}

float Transformation::getSize() const
{
    return size;
}

void Transformation::setPosition(const glm::vec3& newPosition)
{
    position = newPosition;
}

void Transformation::move(const glm::vec3& delta)
{
    position += delta;
}

glm::vec3 Transformation::getPosition() const
{
    return position;
}

void Transformation::apply(ShaderProgram& shaderProgram) const
{
    shaderProgram.setUniform("angle", angle);
    shaderProgram.setUniform("size", size);
    shaderProgram.setUniform("translation", position);
}

void Transformation::applyM4(ShaderProgram& shaderProgram) const
{
    glm::mat4 M = glm::mat4(1.0f);
    M = glm::translate(M, position);
    M = glm::rotate(M, glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
    M = glm::scale(M, glm::vec3(size));
    shaderProgram.setUniform("modelMatrix", M);
}

void Transformation::setModelMatrix(glm::mat4 _modelMatrix)
{
    modelMatrix = _modelMatrix;
}

glm::mat4 Transformation::getMatrix() const
{
    glm::mat4 M = glm::mat4(1.0f);

    for (const auto& child : children)
    {
        M = M * child->getMatrix();
    }
    return M;
}

void Transformation::update(float time)
{
    for (const auto& child : children)
    {
        child->update(time);
    }
}

void Transformation::add(std::shared_ptr<TransformationComponent> tc)
{
    children.push_back(tc);
}