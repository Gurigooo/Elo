#pragma once
#include "UIBox.h"
#include "AniManager.h"
#include "GlobalEntities.h"
#include "Structs.h"
#include <SFML/Graphics.hpp>
#include <vector>
class DialogueBox {
	bool dont_hold_player = false;
	bool finish = false;
	int cooldown = 0;
	std::vector<std::string> message_chain = {};
	
	std::vector<std::string> responses = {};
	int responce_ptr = 0;

	int line_if_overflow = 0;

	std::string text_to_print = "ERROR TEXT";


	sf::Text text_draw_container;
	float current_char = 0;

	// custom stuff
	std::string name = "";
	std::optional<sf::Sprite> portrait;
	//

	
	void update_text();
	void keep_text_wrapped(std::string&);
	sf::Vector2f text_draw_start;
	sf::Vector2f text_draw_end;

	// 10 x 2 pixels
	sf::Vector2f margin = {10,2};
public:
	UIBox background;
	DialogueBox() : text_draw_container(*global_resource_manager.getFont(FONT_NAMES::TALKING)){};
	void update();
	void draw(sf::RenderWindow& window);

	void set_position(sf::Vector2f);
	void set_size(sf::Vector2f);
	void load_conversation(bool,std::string dialogue);
	void add_to_current_conversation(std::string);

	void show();
	void hide();
	bool isFinished();
};