/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

#include "Subject.h"

class Camera : public Subject
{
public:
    explicit Camera(const glm::vec3& eye = glm::vec3(0.0f, 0.0f, 1.75f));

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;

    glm::vec3 getPosition() const;
    glm::vec3 getTarget() const;

    void setPosition(const glm::vec3& newEye);
    void setAspect(int width, int height);

    void moveForward(float distance);
    void moveRight(float distance);

    void rotate(float deltaFi, float deltaAlpha);

private:
    void updateTarget();

    glm::vec3 eye;
    glm::vec3 target;
    glm::vec3 up;

    float alpha;
    float fi;

    float fov;
    float aspect;
    float zNear;
    float zFar;
};
