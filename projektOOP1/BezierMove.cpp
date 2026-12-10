/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */
#include "BezierMove.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x3.hpp>
#include <cmath>

static const glm::mat4 A = glm::mat4(glm::vec4(-1.0, 3.0, -3.0, 1.0),
                                     glm::vec4(3.0, -6.0, 3.0, 0),
                                     glm::vec4(-3.0, 3.0, 0, 0),
                                     glm::vec4(1, 0, 0, 0));

BezierMove::BezierMove(const std::vector<glm::vec3>& points, float speed)
	: points(points), speed(speed), position(points[0]), angle(0.0f)
{
}

void BezierMove::update(float time)
{
	int segments = ((int)points.size() - 1) / 3; //vypocet segmentů
	float u = fmod(time * speed, (float)segments); // 0,5->polovina1.seg, 1.5 ->polovina2.seg <0,3)
	int i = (int)u; //aktualni segment
	float t = u - i; //část aktuálního segmentu parametr t v bezier

	glm::mat4x3 B = glm::mat4x3(points[3 * i], points[3 * i + 1], points[3 * i + 2], points[3 * i + 3]); //matice řídících bodů

	glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
	position = parameters * A * glm::transpose(B);

	glm::vec4 derivative = glm::vec4(3 * t * t, 2 * t, 1.0f, 0.0f); //derivace parametrů
	glm::vec3 tangent = derivative * A * glm::transpose(B);
	angle = atan2(tangent.x, tangent.z); //uhel kam tečný vektor vede, atan2 pozná kvadrant => -1,-1 = 135
}

glm::mat4 BezierMove::getMatrix() const
{
	glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
	return glm::rotate(m, angle, glm::vec3(0.0f, 1.0f, 0.0f));
}

void BezierMove::setPoint(int index, const glm::vec3& point)
{
	points[index] = point;
}

glm::vec3 BezierMove::getPoint(int index) const
{
	return points[index];
}

int BezierMove::getPointCount() const
{
	return (int)points.size();
}
