#include "DynamicTile.h"

void DynamicTile::set_params(std::string name, sf::Vector2i start, int size, int scale) {
	texture_ref = name;
	this->start = start;
	this->scale = (float)scale;
	this->size = size;
}
