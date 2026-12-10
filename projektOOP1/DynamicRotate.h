/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>
class DynamicRotate : public TransformationComponent
{
public:
	DynamicRotate(float angle, glm::vec3 axis, float speed) : angle(angle), axis(axis), speed(speed){}

	void update(float time) override;

	glm::mat4 getMatrix() const override
	{
		return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
	}
private:
	glm::vec3 axis;
	float speed;
	float angle;
};

