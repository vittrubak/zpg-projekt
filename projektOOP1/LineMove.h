/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/vec3.hpp>

class LineMove : public TransformationComponent
{
public:
	LineMove(glm::vec3 a, glm::vec3 b, float speed);

	void update(float time) override;
	glm::mat4 getMatrix() const override;
private:
	glm::vec3 a;
	glm::vec3 b;
	float speed;
	glm::vec3 position;
};
