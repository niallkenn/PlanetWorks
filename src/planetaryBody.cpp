#include "planetaryBody.hpp"
#include <cmath>
#include "glm/gtc/constants.hpp"

static glm::vec3 getSherePoint(const glm::vec3& position, float radius, float latitude, float longitude)
{
	glm::vec3 normal(
		std::cos(latitude) * std::cos(longitude),
		std::sin(latitude),
		std::cos(latitude) * std::sin(longitude)
	);

	return position + normal * (radius + 0.05f);
}

PlanetaryBody::PlanetaryBody(const glm::vec3& position, float radius, float tileSize, Model model)
	: m_tileMesh(), tiles({}), tileSize(tileSize), model(std::move(model)), radius(radius), position(position)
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

			float latitudeStep = glm::pi<float>() / latitudeCount;

			float latitudeMin = -glm::half_pi<float>() + lat * latitudeStep;
			float latitudeMax = latitudeMin + latitudeStep;

			float longitudeMin = lon * longitudeStep;
			float longitudeMax = longitudeMin + longitudeStep;

			Tile tile;

			tile.id = static_cast<unsigned int>(tiles.size());
			tile.normal = glm::normalize(normal);
			tile.position = position + tile.normal * radius;

			tile.corners[0] = getSherePoint(position, radius, latitudeMin, longitudeMin);
			tile.corners[1] = getSherePoint(position, radius, latitudeMin, longitudeMax);
			tile.corners[2] = getSherePoint(position, radius, latitudeMax, longitudeMax);
			tile.corners[3] = getSherePoint(position, radius, latitudeMax, longitudeMin);

			tiles.push_back(tile);
		}
	}

	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;

	for (const Tile& tile : tiles)
	{
		unsigned int base = static_cast<unsigned int>(vertices.size());

		vertices.push_back({ tile.corners[0], glm::normalize(tile.corners[0] - position),{ 0.0f, 0.0f } });
		vertices.push_back({ tile.corners[1], glm::normalize(tile.corners[1] - position),{ 0.0f, 1.0f } });
		vertices.push_back({ tile.corners[2], glm::normalize(tile.corners[2] - position),{ 1.0f, 1.0f } });
		vertices.push_back({ tile.corners[3], glm::normalize(tile.corners[3] - position),{ 1.0f, 0.0f } });

		indices.push_back(base + 0);
		indices.push_back(base + 2);
		indices.push_back(base + 1);

		indices.push_back(base + 0);
		indices.push_back(base + 3);
		indices.push_back(base + 2);
	}

	Texture texture("resources/textures/tile.png", "texture_diffuse");

	std::vector<Texture> textures;
	textures.push_back(std::move(texture));

	m_tileMesh = std::make_unique<Mesh>(
		std::move(vertices),
		std::move(indices),
		std::move(textures),
		0.0f,
		0.0f
	);
}

void PlanetaryBody::draw(Shader& shader)
{
	model.setScale(glm::vec3(radius * 2));
	model.updateMatrices();
	model.bind(shader);
	model.draw(shader);
}

void PlanetaryBody::updateSelectedTiles()
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;

	for (const Tile& tile : tiles)
	{
		if (tile.selected)
		{
			unsigned int base = static_cast<unsigned int>(vertices.size());

			vertices.push_back({ tile.corners[0], glm::normalize(tile.corners[0] - position),{ 0.0f, 0.0f } });
			vertices.push_back({ tile.corners[1], glm::normalize(tile.corners[1] - position),{ 0.0f, 1.0f } });
			vertices.push_back({ tile.corners[2], glm::normalize(tile.corners[2] - position),{ 1.0f, 1.0f } });
			vertices.push_back({ tile.corners[3], glm::normalize(tile.corners[3] - position),{ 1.0f, 0.0f } });

			indices.push_back(base + 0);
			indices.push_back(base + 2);
			indices.push_back(base + 1);

			indices.push_back(base + 0);
			indices.push_back(base + 3);
			indices.push_back(base + 2);
		}
	}

	m_tileMesh->updateBuffers(std::move(vertices), std::move(indices));
}

void PlanetaryBody::drawTiles(Shader& shader)
{
	glm::mat4 currentModel = model.getModelMatrix();

	if (m_tileMesh)
	{
		shader.setMat4("model", glm::mat4(1.0f));
		shader.setBool("unlit", true);
		m_tileMesh->draw(shader);
		shader.setBool("unlit", false);
	}

	shader.setMat4("model", currentModel);
}