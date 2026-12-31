#include "planetaryBody.hpp"
#include <cmath>
#include "glm/gtc/constants.hpp"

PlanetaryBody::PlanetaryBody(const glm::vec3& position, float radius, float tileSize, Model model)
	: tiles({}), tileSize(tileSize), model(std::move(model)), radius(radius), position(position)
{
}

void PlanetaryBody::generateTiles()
{
	tiles.clear();

	unsigned int latitudeCount = static_cast<unsigned int>(std::round(glm::pi<float>() * radius / tileSize));

	for (unsigned int lat = 0; lat < latitudeCount; lat++)
	{
		float latitude = -glm::half_pi<float>() + (lat + 0.5f) * (glm::pi<float>() / latitudeCount);

		float circumference = 2.0f * glm::pi<float>() * radius * std::cos(latitude);

		unsigned int longitudeCount = static_cast<unsigned int>(std::round(circumference / tileSize));

		longitudeCount = std::max(1u, longitudeCount);

		float longitudeStep = glm::two_pi<float>() / longitudeCount;

		for (unsigned int lon = 0; lon < longitudeCount; lon++)
		{
			float longitude = (lon + 0.5f) * longitudeStep;

			glm::vec3 normal(
				std::cos(latitude) * std::cos(longitude),
				std::sin(latitude),
				std::cos(latitude) * std::sin(longitude)
			);

			Tile tile;

			tile.id = static_cast<unsigned int>(tiles.size());
			tile.normal = glm::normalize(normal);
			tile.position = position + tile.normal * radius;

			tiles.push_back(tile);
		}
	}
}

void PlanetaryBody::draw(Shader& shader)
{
	model.draw(shader);
}