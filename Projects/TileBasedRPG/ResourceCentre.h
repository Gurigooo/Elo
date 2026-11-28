#pragma once
#include <iostream>
#include <json-develop/single_include/nlohmann/json.hpp>
#include <fstream>
using json = nlohmann::json;


#include <unordered_map>
#include <string>
#include <memory>
#include <functional>
#include <SFML/Graphics.hpp>
#include "AniManager.h"
#include "GlobalEntities.h"
#include "DynamicTile.h"
#include "Entity.h"

struct ResourceCentre {
	sf::Texture& getTexture(TEXTURE_NAMES);
	sf::Texture& getTexture(std::string);

	sf::Font* getFont(FONT_NAMES);

	am::AniManager* getAnimation(ANIMATION_NAMES);
	am::AniManager& getAnimation(std::string);

	sf::Sprite getItem(std::string);
	DynamicTile getTile(std::string);
	sf::Sprite getItem(std::string,sf::Vector2i,sf::Vector2i);

	ENTC::Entity request_entity(std::string);

public:
	static ResourceCentre& getIn() {
		static ResourceCentre ins;
		return ins;
	}
	bool init();
	ResourceCentre(ResourceCentre const&) = delete;
	void operator=(ResourceCentre const&) = delete;
private:
		ResourceCentre() {};


		void load_entity_json();

		void load_texture(std::string);
		void load_font(std::string);
		void load_animation(std::string);
		void load_item(std::string);
		
		void fail_load() {
			std::cout << "SOMETHING FAILED TO LOAD\n";
			assert(false);
			// Maybe EXIT or even try to find a replacement asset for more complicated stuff
		}
		json entity_file;
			
		//filename to texture ect..
		std::unordered_map<std::string, sf::Texture*> textures{};
		std::unordered_map<std::string, sf::Font*> fonts{};
		std::unordered_map<std::string, am::AniManager*> animations{};


		// this sucks sorry lmao
		std::unordered_map<std::string, std::function<ENTC::Component*()>> component_deserialize_table{
				{"SpriteComponent",[]{return new ENTC::SpriteComponent(error_texture);}},
				{"PlayerControlledComponent",[] {return new ENTC::PlayerControlledComponent();}},
				{"VelocityComponent",[] {return new ENTC::VelocityComponent();}},
				{"AnimationComponent",[] {return new ENTC::AnimationComponent();}},
				{"CollisionComponent",[] {return new ENTC::CollisionComponent();}},
				{"PortalComponent",[] {return new ENTC::PortalComponent();}}
		};


		// name to Texture cause theres more than 1 concept(Might do this with animations as well)
		std::unordered_map<std::string, DynamicTile*> items{};
		
		// keep in code for now ig but probs move to some external thing maybe...
		
		

};

inline ResourceCentre& global_resource_manager = ResourceCentre::getIn();




