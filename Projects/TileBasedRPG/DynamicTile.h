#pragma once
#include <SFML/Graphics.hpp>
struct DynamicTile {
	std::string texture_ref = "";
	sf::Vector2i start = { 0,0 };
	float size = 0;
	float scale = 0;
	void set_params(std::string,sf::Vector2i,int,int);


};