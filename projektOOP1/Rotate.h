/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>
class Rotate : public TransformationComponent
{
public:
	Rotate(const float angle, const glm::vec3& axis) : angle(angle), axis(axis){}
	
	glm::mat4 getMatrix() const override
	{
		return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
	}	

private:
	float angle;
	glm::vec3 axis;
};

