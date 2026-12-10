/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "LineMove.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

LineMove::LineMove(glm::vec3 a, glm::vec3 b, float speed) : a(a), b(b), speed(speed), position(a)
{
}

void LineMove::update(float time)
{
	float t = fmod(time * speed, 2.0f); // <0,2)
	if (t > 1.0f) // směr zpátky
		t = 2.0f - t;

	position = a + t * (b - a);
}

glm::mat4 LineMove::getMatrix() const
{
	return glm::translate(glm::mat4(1.0f), position);
}
