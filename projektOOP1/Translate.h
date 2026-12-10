/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>
class Translate : public TransformationComponent
{
public:
	Translate(glm::vec3 translation) : translation(translation){}

	glm::mat4 getMatrix() const override
	{
		return glm::translate(glm::mat4(1.0f), translation);
	}
private:
	glm::vec3 translation;
};

