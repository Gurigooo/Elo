#pragma once
#include <map>
#include <SFML/Graphics.hpp>
#include "GlobalEntities.h"
#include "Structs.h"
#include "SpriteStats.h"

struct ActionBar {
	ActionBar() {};

	sf::Vector2f position = {};
	sf::Vector2f size = {};
	//sf::Sprite action_bar_background;



	const int LENGTH_OF_TURN = 10000;
	const int STAM_MULT = LENGTH_OF_TURN * 0.01;
	const float LERP_TIME = 1 + FRAME_RATE * 0.01;

	int SPEED = 1;


	std::vector<std::pair<SpriteStats*, std::pair<float, float>>> action_bar{};
	

	// when ap gets updated
	void push_to_action_bar(SpriteStats*);
	//
	SpriteStats* pop_from_action_bar();
	bool check_if_can_pop();
	void clear();

	void move();
	void update_action_bar();
	void draw_action_bar(sf::RenderWindow& window);
	void speed_up();
	void lerp_action_bar();
	
	bool players_win();
	bool enemies_win();
	std::vector<SpriteStats*> return_all();
	std::vector<SpriteStats*> return_enemies();
	std::vector<SpriteStats*> return_players();
	bool if_exists(SpriteStats*);
	int action_point_equation(SpriteStats*); 

	void print();

};
