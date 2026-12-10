/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Camera.h"

#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>

// limits so the camera does not flip over
static const float MIN_ALPHA = glm::radians(5.0f);
static const float MAX_ALPHA = glm::radians(175.0f);

Camera::Camera(const glm::vec3& eye)
    : eye(eye), target(0.0f, 0.0f, -1.0f), up(0.0f, 1.0f, 0.0f),
      alpha(glm::half_pi<float>()), fi(-glm::half_pi<float>()),
      fov(60.0f), aspect(4.0f / 3.0f), zNear(0.1f), zFar(100.0f)
{
    updateTarget();
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(eye, eye + target, up);
}

glm::mat4 Camera::getProjectionMatrix() const
{
    return glm::perspective(glm::radians(fov), aspect, zNear, zFar);
}

glm::vec3 Camera::getPosition() const
{
    return eye;
}

glm::vec3 Camera::getTarget() const
{
    return target;
}

void Camera::setPosition(const glm::vec3& newEye)
{
    eye = newEye;
    notify();
}

void Camera::setAspect(int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    aspect = width / (float)height;
    notify();
}

void Camera::moveForward(float distance)
{
    glm::vec3 forward = glm::normalize(glm::vec3(target.x, 0.0f, target.z));
    eye += forward * distance;
    notify();
}

void Camera::moveRight(float distance)
{
    glm::vec3 right = glm::normalize(glm::cross(target, up));
    eye += right * distance;
    notify();
}

void Camera::rotate(float deltaFi, float deltaAlpha)
{
    fi += deltaFi;
    fi = std::fmod(fi, glm::two_pi<float>());

    alpha = std::clamp(alpha + deltaAlpha, MIN_ALPHA, MAX_ALPHA);

    updateTarget();
    notify();
}

void Camera::updateTarget()
{
    target.x = sin(alpha) * cos(fi);
    target.z = sin(alpha) * sin(fi);
    target.y = cos(alpha);
}
