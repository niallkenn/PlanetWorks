#ifndef TILE_HPP
#define TILE_HPP

#include "glm/glm.hpp"

struct Tile
{
	unsigned int id;

	glm::vec3 position;
	glm::vec3 normal;

	glm::vec3 corners[4];

	bool occupied = false;
	bool selected = false;
	int buildingID = -1;
};

#endif // !TILE_HPP
