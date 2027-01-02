#include <building.hpp>

Building::Building(Model model, unsigned int id)
	: model(std::move(model)), occupiedTiles({}), id(id)
{

}

void Building::draw(Shader& shader)
{
	model.draw(shader);
}