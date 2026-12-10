/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */
#pragma once
#include "TransformationComponent.h"
#include <glm/vec3.hpp>
#include <vector>

class BezierMove : public TransformationComponent
{
public:
	BezierMove(const std::vector<glm::vec3>& points, float speed);
	void update(float time) override;
	glm::mat4 getMatrix() const override;
	void setPoint(int index, const glm::vec3& point);
	glm::vec3 getPoint(int index) const;
	int getPointCount() const;
private:
	std::vector<glm::vec3> points; // 3k+1 points = k cubic segments
	float speed;
	glm::vec3 position;
	float angle;
};
