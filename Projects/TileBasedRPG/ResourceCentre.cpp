#include "ResourceCentre.h"


bool ResourceCentre::init() {
	std::cout << "GETTING INIT\n";
	textures.reserve(name_to_filename_textures.size());


	// init textures
	for (auto texture_to_load : name_to_filename_textures) {
		load_texture(texture_to_load.second);
	}
	//
	

	// init fonts
	for (auto font_to_load : name_to_filename_fonts) {
		load_font(font_to_load.second);
	}
	// 


	/*init_animations */
	for (auto animation_to_load : name_to_filename_animation) {
		load_animation(animation_to_load.second);
	}
	for (auto item_to_load : items_to_load) {
		load_item(item_to_load);
	}

	load_entity_json();

	return true;
}


void ResourceCentre::load_entity_json() {
	std::ifstream entity_(ENTITY_FILE_DIR);
	if (!entity_) {
		std::cerr << "ENTITY NOT LOADED PROPERLY\n";
		exit(1);
	}

	try {
		entity_file = json::parse(entity_);
	}
	catch (json::parse_error e) {
		std::cout << e.what() << std::endl;
		exit(1);
	}
	entity_.close();
}
	
ENTC::Entity ResourceCentre::request_entity(std::string name) {
	ENTC::Entity e;
	if (entity_file.find(name) == entity_file.end()) {
		std::cerr << name + " doesnt exist in entity file\n";
		return e;
	}

	json components_json = entity_file.at(name);

	for (json component_json : components_json) {
		std::string comp_name = component_json.at("ComponentName").get<std::string>();
		if (component_deserialize_table.find(comp_name) == component_deserialize_table.end()) {
			std::cerr << comp_name + " isnt a real component\n";
			continue;
		}
		ENTC::Component* c = component_deserialize_table.at(comp_name)();
		try {
			c->define_component(component_json);
		}
		catch (json::exception e) {
			std::cerr << e.what() <<  " " + name + " " + comp_name << '\n';

			continue;
		}
		e.components.emplace(comp_name, c);
	}
	return e;
}

void ResourceCentre::load_item(std::string filepath) {
	std::ifstream item_input("assets/" + filepath);
	json to_json;
	item_input >> to_json;

	for (auto item : to_json) {
		DynamicTile* tile = new DynamicTile();

		std::string nameitem = item["name"].get<std::string>();

		std::string sprite_sheet_name = item["spritesheet"].get<std::string>();

		int startx = item["start"][0];
		int starty = item["start"][1];
		
		int size = item["size"].get<int>();
		int scale = item["scale"].get<int>();

		
		tile->set_params(sprite_sheet_name, { startx,starty }, size, scale);
		items.emplace(nameitem, tile);
	}

}

void ResourceCentre::load_texture(std::string filepath) {
	sf::Texture* t = new sf::Texture();

	if (!t->loadFromFile("assets/"+filepath)) {
		fail_load();
	};
	t->setSmooth(false);
	textures.emplace(filepath, t);
}

void ResourceCentre::load_font(std::string filepath) {
	sf::Font* f = new sf::Font();

	if (!f->openFromFile("assets/"+filepath)) {
		fail_load();
	};

	f->setSmooth(false);

	if (filepath == "fonts/menu2.ttf")f->setSmooth(true);
	fonts.emplace(filepath, f);
}

void ResourceCentre::load_animation(std::string filepath) {
	am::AniManager* a = new am::AniManager();
	std::ifstream anim_input_file("assets/"+filepath);

	if (!anim_input_file) {
		fail_load();
	}
	json to_json;
	anim_input_file >> to_json;
	for (auto i : to_json) {
		std::string sheet_name = i["sheet_n"].get<std::string>();
		std::string sheet_texture = i["sheet_t"].get<std::string>();
		int size = i["size"].get<int>();

		a->addTexture(sheet_name,*textures.at(sheet_texture));
		a->setSpriteSize(size);

		for (auto it = i["animations"].begin(); it != i["animations"].end(); it++) {
			a->setAnimation(it.key(), sheet_name, { it.value()["num_frames"].get<int>(),it.value()["row"].get<int>() }, it.value()["framePerSecond"].get<int>());
		}
	}
	animations.emplace(filepath, a);
}

sf::Texture& ResourceCentre::getTexture(TEXTURE_NAMES key) {
	std::string actual_texture_key = name_to_filename_textures.at(key);
	return getTexture(actual_texture_key);
}

sf::Texture& ResourceCentre::getTexture(std::string key) {
	
	auto it = textures.find(key);

	if (it != textures.end()) {
		return *textures.at(key);
	}
	else {
		std::cout << key + " Has Not Been Previously Loaded\n";
		//i did something wrong
		exit(0);
	}
}

sf::Font* ResourceCentre::getFont(FONT_NAMES key) {
	std::string actual_font_key = name_to_filename_fonts.at(key);
	auto it = fonts.find(actual_font_key);

	if (it != fonts.end()) {
		return fonts.at(actual_font_key);
	}
	else {
		std::cout << actual_font_key + " Has Not Been Previously Loaded\n";
		
		//i did something wrong
		exit(0);
	}
}

am::AniManager& ResourceCentre::getAnimation(std::string key) {
	auto it = animations.find(key);

	if (it != animations.end()) {
		return *animations.at(key);
	}
	else {
		std::cout << key + " Has Not Been Previously Loaded\n";

		// i did something wrong
		exit(2);
	}

}
am::AniManager* ResourceCentre::getAnimation(ANIMATION_NAMES key) {
	std::string actual_animation_key = name_to_filename_animation.at(key);
	auto it = animations.find(actual_animation_key);

	if (it != animations.end()) {
		return animations.at(actual_animation_key);
	}
	else {
		std::cout << actual_animation_key + " Has Not Been Previously Loaded\n";

		// i did something wrong
		exit(2);
	}
}
										// start and end are relative to the tile not spritesheet
sf::Sprite ResourceCentre::getItem(std::string item_name, sf::Vector2i start_of_tile, sf::Vector2i size) {
	if (items.find(item_name) != items.end()) {
		sf::Sprite s(global_resource_manager.getTexture(items.at(item_name)->texture_ref));

		s.setTextureRect(sf::IntRect(items.at(item_name)->start + start_of_tile, size));
		s.setScale({ (float)items.at(item_name)->scale,(float)items.at(item_name)->scale });

		return s;
	}
	else {
		std::cout << item_name + " has not been previously loaded \n";

		// i did something wrong
		exit(1);
	}
}
DynamicTile ResourceCentre::getTile(std::string item_name) {
	if (items.find(item_name) != items.end()) {
		return *items.at(item_name);
	}
	else {
		std::cout << item_name + "  has not been previously loaded \n";

		// i did something wrong
		exit(1);
	}
}
sf::Sprite ResourceCentre::getItem(std::string item_name) {
	if (items.find(item_name) != items.end()) {
		sf::Sprite s(global_resource_manager.getTexture(items.at(item_name)->texture_ref));

		s.setTextureRect(sf::IntRect(items.at(item_name)->start, { (int)items.at(item_name)->size,(int)items.at(item_name)->size }));
		s.setScale({ (float)items.at(item_name)->scale,(float)items.at(item_name)->scale });

		return s;
	}else{
		std::cout << item_name + " has not been previously loaded \n";
		
		// i did something wrong
		exit(1);
	}
}

