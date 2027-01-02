#ifndef BUILDING_HPP
#define BULIDING_HPP

#include "model.hpp"

class Building
{
private:
	
public:
	Building(Model model, unsigned int id);

	~Building() = default;

	Building(const Building&) = delete;
	Building& operator=(const Building&) = delete;

	Building(Building&&) = default;
	Building& operator=(Building&&) = default;

	void draw(Shader& shader);

	Model model;
	std::vector<unsigned int> occupiedTiles;
	unsigned int id;
};

#endif // !BUILDING_HPP
