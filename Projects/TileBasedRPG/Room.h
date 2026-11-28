#pragma once
#include <SFML/Graphics.hpp>
#include <json-develop/single_include/nlohmann/json.hpp>
using json = nlohmann::json;


#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include <array>
#include <list>
#include "Entity.h"
#include "ResourceCentre.h"
#include "Camera.h"


class Room {
	public:
		Room(const std::string&);
		Room() {};
		bool can_start_battle = false;
		Room& operator=(const Room&);
		void clean_room();
		std::array<std::list<ENTC::Entity>,5> array_of_layers;
		std::string name_of_room = "";
		int playerlayer = 0;
	private:
		void setupTileLayer(json&,int&);
		void setupObjectLayer(json&,int&);
		std::array<std::shared_ptr<sf::Texture>,5> array_of_tilemaps;
};