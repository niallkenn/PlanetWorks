#ifndef VERT_HPP
#define VERT_HPP

#include <glm/glm.hpp>

struct Vertex {
	glm::vec3 Position;
	glm::vec3 Normal;
	glm::vec2 TexCoords;
};

#endif VERT_HPP