#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "UIBox.h"
#include "GlobalEntities.h"
#include "ResourceCentre.h"
#include "SpriteStats.h"
#include "Structs.h"
class PlayerCard {
	const float PLAYERCARDWIDTH = 195;
	const float PLAYERCARDHEIGHT = 73;

	const float PLAYERCARDHEADERCOLUMNHP = PLAYERCARDWIDTH * 0.5f;
	const float PLAYERCARDHEADERCOLUMNSTAMINA = PLAYERCARDWIDTH * 0.46f;

	const float PLAYERHPROW = PLAYERCARDHEIGHT * 0.35f;
	const float PLAYERSTAMINAROW = PLAYERCARDHEIGHT * 0.75f;

	const int SMALLTEXT = 20;
	const int BIGTEXT = 24;
	
	sf::Vector2f position = {};
	SpriteStats* player;

	std::vector<sf::Sprite> effect_draw_icons = {};
	sf::Text ally_name;

	sf::Text hp;
	sf::Text hp_amount;

	sf::Text stamina;
	sf::Text stamina_amount;

	int effect_box_transparency = 128;
	int effect_box_transparency_inc = 10;



	UIBox player_card;	

	void maintain_effect_info();
	void setup();

public:
	void move(sf::Vector2f&);
	
	void update();
	void draw(sf::RenderWindow& window);
	PlayerCard(SpriteStats* ally, sf::Vector2f position);
	PlayerCard();
	void change_player_card_content(SpriteStats*,sf::Vector2f);
	//maybe a change Position/Hide TODO

};