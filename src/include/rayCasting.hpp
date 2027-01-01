#ifndef RC_HPP
#define RC_HPP

#include "glm/glm.hpp"

bool rayIntersectsTriangle(
	const glm::vec3& rayOrigin,
	const glm::vec3& rayDirection,
	const glm::vec3& a,
	const glm::vec3& b,
	const glm::vec3& c,
	float& distance
);

#endif // RC_HPP