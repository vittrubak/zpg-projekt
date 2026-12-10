/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once
#include "TransformationComponent.h"
#include <glm/vec3.hpp>

class RandomMove : public TransformationComponent
{
public:
	RandomMove(glm::vec3 center, float radius, float speed);

	void update(float time) override;
	glm::mat4 getMatrix() const override;
private:
	glm::vec3 randomPoint() const;

	glm::vec3 center;
	float radius;
	float speed;
	glm::vec3 position;
	glm::vec3 target;
	float lastTime = 0.0f;
};
