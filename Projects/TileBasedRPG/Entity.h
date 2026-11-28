#pragma once
#include <SFML/Graphics.hpp>

#include <unordered_map>
#include <memory>
#include <vector>
#include <list>
#include <iostream>
#include <string>
#include <json-develop/single_include/nlohmann/json.hpp>
using json = nlohmann::json;

#include "AniManager.h"
namespace ENTC {
	struct Component {
		virtual ~Component() {};
		virtual void define_component(json&) {};
	};

	struct Entity {
		int id = -1;
		int curr_layer = -1;
		// array of components
		std::unordered_map<std::string, Component*> components = {};
		void clean_entity();
		void move_entity_to(int x, int y);
		void scale_to(int width, int height);
		const sf::Vector2f getPositionCentre() const;
	};

	struct VelocityComponent : public Component {
		float base_speed = 1;
		sf::Vector2f velocity = { 0,0 };
		void define_component(json&)override;

	};
	struct SpriteComponent : public Component {
		sf::Sprite current_sprite;
		SpriteComponent(const sf::Texture&);
		void define_component(json&) override;
	};
	struct CollisionComponent : public Component {
		float x;
		float y;
		float width;
		float height;
		sf::FloatRect collision_box;
		bool isStatic = true;
		std::vector<int> entities_colliding_with;
			
		void define_component(json&) override;
	};

	struct AnimationComponent : public Component {
		am::AniManager animation_manager;
		float animation_speed;
		void define_component(json&) override;
	};
	struct PlayerControlledComponent : public Component {
		bool on = true;
		int sleep_counter = 0;
		// i dont think this actually has to contain anything
	};
	struct DialogueComponent : public Component {
		// vector of strings?? 
	};
	struct PortalComponent : public Component {
		std::string dir_of_room;
		float x_to_spawn;
		float y_to_spawn;

		void define_component(json&) override;
		// dir of room to go to
		// x loc of room to go to
		// y loc of toom to go to 
	};

	void update_player_components(std::list<Entity>& list_of_entities);
	void update_velocity_components(std::list<Entity>& list_of_entities);
	void check_collision_components(std::list<Entity>& list_of_entities);
	void print_collisions(std::list<Entity>& list_of_entities,sf::RenderWindow&);
	void update_collision_box_positions(std::list<Entity>& list_of_entities);

	void enforce_static_collidables(std::list<Entity>& list_of_entities);

	void y_sort(std::list<Entity>&);
	bool y_sorting_algorithm(ENTC::Entity & a, ENTC::Entity& b);

	void draw_entities(std::list<Entity>& list_of_entities, sf::RenderWindow& temp_window);
	ENTC::PortalComponent* room_switch(std::list<Entity>& list_of_entities);
	
	bool does_component_exist(std::vector<std::string>, ENTC::Entity& e);
	Entity& find_entity_with_id(std::list<Entity>& list_of_entities,int id);
	std::optional<Entity> find_entity_with_player_component(std::list<Entity>& entities);
};

// inherit from component with collisions,sprite/transform ect