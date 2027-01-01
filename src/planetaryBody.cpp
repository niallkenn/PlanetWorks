#include "planetaryBody.hpp"
#include <cmath>
#include <limits>
#include "glm/gtc/constants.hpp"
#include "rayCasting.hpp"

static glm::vec3 spherifyCube(const glm::vec3& p)
{
	float x2 = p.x * p.x;
	float y2 = p.y * p.y;
	float z2 = p.z * p.z;

	return glm::vec3(
		p.x * std::sqrt(1.0f - y2 * 0.5f - z2 * 0.5f + (y2 * z2) / 3.0f),
		p.y * std::sqrt(1.0f - z2 * 0.5f - x2 * 0.5f + (z2 * x2) / 3.0f),
		p.z * std::sqrt(1.0f - x2 * 0.5f - y2 * 0.5f + (x2 * y2) / 3.0f)
	);
}

PlanetaryBody::PlanetaryBody(const glm::vec3& position, float radius, float tileSize, Model model)
	: m_tileMesh(), m_gridMesh(), tiles({}), tileSize(tileSize), model(std::move(model)), radius(radius), position(position), gridOn(false)
{
}

void PlanetaryBody::generateTiles()
{
	tiles.clear();

	// Number of divisions along each cube face.
	// Increase this for smaller tiles.
	int divisions = static_cast<int>(
		std::ceil((radius * 2.0f) / tileSize)
		);

	divisions = std::max(divisions, 1);

	float step = 2.0f / divisions;
	float surfaceRadius = radius + 0.05f;

	unsigned int tileID = 0;

	// Six cube faces.
	for (int face = 0; face < 6; face++)
	{
		for (int y = 0; y < divisions; y++)
		{
			for (int x = 0; x < divisions; x++)
			{
				float u0 = -1.0f + x * step;
				float u1 = u0 + step;

				float v0 = -1.0f + y * step;
				float v1 = v0 + step;

				glm::vec3 cubeCorners[4];

				// Construct the four corners of this cube tile.
				switch (face)
				{
				case 0: // +X
					cubeCorners[0] = { 1, v0, u0 };
					cubeCorners[1] = { 1, v0, u1 };
					cubeCorners[2] = { 1, v1, u1 };
					cubeCorners[3] = { 1, v1, u0 };
					break;

				case 1: // -X
					cubeCorners[0] = { -1, v0, -u0 };
					cubeCorners[1] = { -1, v0, -u1 };
					cubeCorners[2] = { -1, v1, -u1 };
					cubeCorners[3] = { -1, v1, -u0 };
					break;

				case 2: // +Y
					cubeCorners[0] = { u0, 1, -v0 };
					cubeCorners[1] = { u1, 1, -v0 };
					cubeCorners[2] = { u1, 1, -v1 };
					cubeCorners[3] = { u0, 1, -v1 };
					break;

				case 3: // -Y
					cubeCorners[0] = { u0, -1, v0 };
					cubeCorners[1] = { u1, -1, v0 };
					cubeCorners[2] = { u1, -1, v1 };
					cubeCorners[3] = { u0, -1, v1 };
					break;

				case 4: // +Z
					cubeCorners[0] = { u0, v0, 1 };
					cubeCorners[1] = { u1, v0, 1 };
					cubeCorners[2] = { u1, v1, 1 };
					cubeCorners[3] = { u0, v1, 1 };
					break;

				case 5: // -Z
					cubeCorners[0] = { -u0, v0, -1 };
					cubeCorners[1] = { -u1, v0, -1 };
					cubeCorners[2] = { -u1, v1, -1 };
					cubeCorners[3] = { -u0, v1, -1 };
					break;
				}

				Tile tile{};
				tile.id = tileID++;

				glm::vec3 centre(0.0f);

				for (int i = 0; i < 4; i++)
				{
					tile.corners[i] =
						position +
						spherifyCube(cubeCorners[i]) * surfaceRadius;

					centre += tile.corners[i];
				}

				tile.position = centre / 4.0f;
				tile.normal = glm::normalize(tile.position - position);

				tiles.push_back(tile);
			}
		}
	}

	std::vector<Texture> textures{};
	Texture texture("resources/textures/tileFilled.png", "texture_diffuse");
	textures.push_back(std::move(texture));

	m_tileMesh = std::make_unique<Mesh>(
		std::vector<Vertex>{},
		std::vector<unsigned int>{},
		std::move(textures),
		0.0f,
		0.0f
	);

	generateTileGrid();
	updateSelectedTiles();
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
		if (tile.selected == true)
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

void PlanetaryBody::updateTileTexture(Texture texture)
{
	std::vector<Texture> textures{};
	textures.push_back(std::move(texture));
	m_tileMesh->material.textures = std::move(textures);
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

void PlanetaryBody::generateTileGrid()
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;

	for (const Tile& tile : tiles)
	{
		for (int i = 0; i < 4; i++)
		{
			const glm::vec3& a = tile.corners[i];
			const glm::vec3& b = tile.corners[(i + 1) % 4];

			unsigned int index = static_cast<unsigned int>(vertices.size());

			Vertex v1;
			v1.position = a;
			v1.normal = tile.normal;

			Vertex v2;
			v2.position = b;
			v2.normal = tile.normal;

			vertices.push_back(v1);
			vertices.push_back(v2);

			indices.push_back(index);
			indices.push_back(index + 1);
		}
	}

	std::vector<Texture> textures{};
	Texture texture("resources/textures/tileBorder.png", "texture_diffuse");
	textures.push_back(std::move(texture));

	m_gridMesh = std::make_unique<Mesh>(
		std::move(vertices),
		std::move(indices),
		std::move(textures),
		0.0f,
		0.0f
	);
}

void PlanetaryBody::drawTileGrid(Shader& shader)
{
	if (!m_gridMesh)
	{
		return;
	}

	shader.setMat4("model", glm::mat4(1.0f));

	m_gridMesh->draw(shader, GL_LINES);
}

int PlanetaryBody::getSelectedTile(const glm::vec3& rayOrigin, const glm::vec3& rayDirection)
{
	float closestDistance = std::numeric_limits<float>::max();

	int closestTile = -1;

	for (const Tile& tile : tiles)
	{
		float distance;
		if (rayIntersectsTriangle(
			rayOrigin,
			rayDirection,
			tile.corners[0],
			tile.corners[2],
			tile.corners[1],
			distance))
		{
			if (distance < closestDistance)
			{
				closestDistance = distance;
				closestTile = static_cast<int>(tile.id);
			}
		}

		if (rayIntersectsTriangle(
			rayOrigin,
			rayDirection,
			tile.corners[0],
			tile.corners[3],
			tile.corners[2],
			distance))
		{
			if (distance < closestDistance)
			{
				closestDistance = distance;
				closestTile = static_cast<int>(tile.id);
			}
		}
	}

	return closestTile;
}

void PlanetaryBody::selectTile(int tileID)
{
	for (Tile& tile : tiles)
	{
		tile.selected = false;
	}

	if (tileID >= 0 && tileID < static_cast<int>(tiles.size()))
	{
		tiles[tileID].selected = !tiles[tileID].selected;
	}

	updateSelectedTiles();
}