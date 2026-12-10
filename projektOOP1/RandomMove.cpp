/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "RandomMove.h"
#include <cstdlib>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

static float randomRange(float min, float max)
{
	return min + (max - min) * (rand() / (float)RAND_MAX);
}

RandomMove::RandomMove(glm::vec3 center, float radius, float speed)
	: center(center), radius(radius), speed(speed), position(center), target(center)
{
}

glm::vec3 RandomMove::randomPoint() const
{
	return center + glm::vec3(randomRange(-radius, radius), randomRange(-0.5f, 0.5f) * radius, randomRange(-radius, radius));
}

void RandomMove::update(float time)
{
	float dt = time - lastTime;
	lastTime = time;

	glm::vec3 toTarget = target - position;
	float distance = glm::length(toTarget);
	if (distance < 0.05f)
	{
		target = randomPoint();
		return;
	}

	float step = speed * dt;
	if (step >= distance)
		position = target;
	else
		position += toTarget / distance * step;
}

glm::mat4 RandomMove::getMatrix() const
{
	return glm::translate(glm::mat4(1.0f), position);
}
