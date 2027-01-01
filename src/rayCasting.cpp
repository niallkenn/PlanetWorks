#include "rayCasting.hpp"

bool rayIntersectsTriangle(
	const glm::vec3& rayOrigin,
	const glm::vec3& rayDirection,
	const glm::vec3& a,
	const glm::vec3& b,
	const glm::vec3& c,
	float& distance
)
{
	const float EPSILON = 0.000001f;

	glm::vec3 edge1 = b - a;
	glm::vec3 edge2 = c - a;

	glm::vec3 h = glm::cross(rayDirection, edge2);
	float determinant = glm::dot(edge1, h);	

	if (std::abs(determinant) < EPSILON)
	{
		return false;
	}

	float inverseDet = 1.0f / determinant;

	glm::vec3 s = rayOrigin - a;

	float u = inverseDet * glm::dot(s, h);

	if (u < 0.0f || u > 1.0f)
	{
		return false;
	}

	glm::vec3 q = glm::cross(s, edge1);

	float v = inverseDet * glm::dot(rayDirection, q);

	if (v < 0.0f || u + v > 1.0f)
	{
		return false;
	}

	float t = inverseDet * glm::dot(edge2, q);

	if (t > EPSILON)
	{
		distance = t;
		return true;
	}

	return false;
}