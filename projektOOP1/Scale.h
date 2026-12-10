/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>

class Scale : public TransformationComponent
{
public:
	Scale(glm::vec3 scaling) : scaling(scaling) {}

	glm::mat4 getMatrix() const override
	{
		return glm::scale(glm::mat4(1.0f), scaling);
	}
private:
	glm::vec3 scaling;
};

