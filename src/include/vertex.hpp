#ifndef VERT_HPP
#define VERT_HPP

#include <glm/glm.hpp>

struct Vertex {
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec2 texCoords;
};

#endif VERT_HPP