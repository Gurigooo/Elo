#include "Room.h"


Room::Room(const std::string& room_dir) {

	std::ifstream room_file(room_dir);
	if (!room_file) {
		std::cerr << room_dir << " not found\n";
		exit(1);
	}

	json room_json;
	
	try {
		room_file >> room_json;
	}
	catch (json::parse_error e) {
		std::cerr << e.what() << " " + room_dir << " NOT VALID JSON FILE\n";
		exit(1);
	}

	int id = 0;
	try {
		name_of_room = room_json.at("name").get<std::string>();
		playerlayer = room_json.at("playerlayer").get<int>();
		for (json& layer : room_json["layers"]) {

			if (!layer["isFetchingEntities"].get<bool>()) {
				setupTileLayer(layer, id);

			}
			else if (layer["isFetchingEntities"].get<bool>()) {
				setupObjectLayer(layer, id);
			}
		}
	}
	catch (json::exception e) {
		std::cerr << e.what() << " " + room_dir + " Something is wrong in this scene file\n";
		exit(1);
	}
	if (room_json.find("enemies") != room_json.end())
		can_start_battle = room_json.at("enemies").get<bool>();

	std::cout << can_start_battle << '\n';
	room_file.close();
}

Room& Room::operator=(const Room& new_room){
	this->clean_room();
	
	this->playerlayer = new_room.playerlayer;
	this->array_of_layers = new_room.array_of_layers;
	this->array_of_tilemaps = new_room.array_of_tilemaps;
	this->can_start_battle = new_room.can_start_battle;
	this->name_of_room = new_room.name_of_room;

	
	return *this;
}

void Room::clean_room(){
	for (std::list<ENTC::Entity>& layer : array_of_layers) {
		for (ENTC::Entity& entity : layer) {
			entity.clean_entity();
		}
		layer.clear();
	}
	for (auto& u : array_of_tilemaps) {
		u.reset();
	}
}

void Room::setupObjectLayer(json& object_layer,int& id) {
	int layer_num = object_layer["layer"].get<int>();

	for (auto& object : object_layer.at("tilemap")) {
		ENTC::Entity e = global_resource_manager.request_entity(object.at("id").get<std::string>());

		if (object.contains("x") && object.contains("y")) {
			int xPos = object.at("x");
			int yPos = object.at("y");
			e.move_entity_to(xPos, yPos);
		}

		if (object.contains("width") && object.contains("height") && !object.contains("point")) {
			int width = object.at("width");
			int height = object.at("height");
			e.scale_to(width, height);
		}

		e.id = id;
		e.curr_layer = layer_num;
		array_of_layers[layer_num].push_back(e);
		id++;
	}
}

void Room::setupTileLayer(json& tile_layer,int& id) {
	int layer_num = tile_layer["layer"].get<int>();

	int width = tile_layer["width"].get<int>();

	int tilesize = tile_layer["tilesize"].get<int>();

	int startx = tile_layer["startx"].get<int>();
	int starty = tile_layer["starty"].get<int>();
	int scale_factor = tile_layer["scale"].get<int>();
	std::vector<int> tile_map = tile_layer["tilemap"].get<std::vector<int>>();

	sf::Texture& texturetileset = global_resource_manager.getTexture(tile_layer["tileset"].get<std::string>());
	
	int numtileswidth = (texturetileset.getSize().x / 8);

	sf::RenderTexture tilemap({ unsigned int(width * tilesize * scale_factor),unsigned int(tile_map.size() / width * tilesize * scale_factor)});
	tilemap.clear(sf::Color::Transparent);
	for (int index = 0; index < tile_map.size(); index++) {
		sf::Sprite tile(texturetileset);
		
		int texture_id = tile_map[index] == 0 ? 0 : tile_map[index] - 1;
		int x_pos_in_texture = (texture_id % numtileswidth) * 8;
		int y_pos_in_texture = ((int)(texture_id / numtileswidth) * 8);


		tile.setTextureRect(sf::IntRect({ x_pos_in_texture,y_pos_in_texture }, { tilesize,tilesize}));
		tile.setScale({ (float)scale_factor,(float)scale_factor});
		
		float currx = (index % width) * (tilesize * scale_factor);
		float curry = (int)(index / width) * (tilesize * scale_factor);
		
		tile.setPosition({startx + currx,starty + curry});
		tilemap.draw(tile);
	}
	tilemap.display();
	
	
	sf::Texture t = tilemap.getTexture();
	std::shared_ptr<sf::Texture> shared_t = std::make_shared<sf::Texture>(t);
	array_of_tilemaps[layer_num] = (std::move(shared_t));
	
	ENTC::Entity e;
	ENTC::SpriteComponent* c = new ENTC::SpriteComponent(*array_of_tilemaps[layer_num].get());
	
	e.components.emplace("SpriteComponent", c);
	e.id = id;
	e.curr_layer = layer_num;
	array_of_layers[layer_num].push_back(e);
	id++;

}

