#ifndef PB_HPP
#define PB_HPP

#include "tile.hpp"
#include "model.hpp"
#include <vector>
#include <memory>

class PlanetaryBody
{
private:
	std::unique_ptr<Mesh> m_tileMesh;
	std::unique_ptr<Mesh> m_gridMesh;

public:
	PlanetaryBody(const glm::vec3& position, float radius, float tileSize, Model model);
	
	~PlanetaryBody() = default;

	PlanetaryBody(const PlanetaryBody&) = delete;
	PlanetaryBody& operator=(const PlanetaryBody&) = delete;

	PlanetaryBody(PlanetaryBody&&) = default;
	PlanetaryBody& operator=(PlanetaryBody&&) = default;

	std::vector<Tile> tiles;
	float tileSize;
	Model model;
	float radius;
	glm::vec3 position;
	bool gridOn;

	void generateTiles();
	void generateTileGrid();
	void draw(Shader& shader);
	void drawTiles(Shader& shader);
	void drawTileGrid(Shader& shader);

	void updateSelectedTiles();
	void updateTileTexture(Texture texture);

	int getSelectedTile(const glm::vec3& rayOrigin, const glm::vec3& rayDirection);

	void selectTile(int tileID, bool shift);
};

#endif // PB_HPP