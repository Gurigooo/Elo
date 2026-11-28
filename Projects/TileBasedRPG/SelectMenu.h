#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <map>
#include <algorithm>

#include "GlobalEntities.h"
#include "ResourceCentre.h"
#include "Structs.h"
#include "UIBox.h"
#include "SpriteStats.h"
#include "Ability.h"


class SelectMenu {

		bool keyIsDown = false;

		// menu stuff
		void sort_options();
		float SELECTMENUWIDTH_MINIMUM = 25;
		float SELECTMENUHEIGHT = 100;

		ABILITYPLACE menu_previous_place = ABILITYPLACE::ROOT;
		ABILITYPLACE menu_curr_place = ABILITYPLACE::ROOT;
		std::map<ABILITYPLACE , std::vector<std::variant< std::pair<Ability,bool>, ABILITYPLACE>>> _options;
	
		std::vector<sf::Text> options_text;


		// choose stuff
		int pointer = 0;
		std::optional<Ability> curr_action;
		void goBack();
		void goForward();
		void updateText();
		void startTargeting();
		void setPointerPosition();

		//select stuff
		std::vector<SpriteStats*> targets;
		void updateTargets();
		bool enemySide = true;
		int target_pointer = 0;

		std::map<bool, std::vector<SpriteStats*>> enemies_and_players = {};

		 // Specifically for BattleSystem
		MenuState menu_animate_status = MenuState::NONE;
	public:
		bool isNone();
		bool isChoosing();
		bool isFinished();
		bool isSelecting();
		void resetMenu();
		
		SelectMenu(std::vector<SpriteStats*>,std::vector<SpriteStats*>);
		SelectMenu() {};

		void setupMenu(SpriteStats*);
		void update();
		void draw(sf::RenderWindow&);

		Ability getCurrentAction();
		std::vector<SpriteStats*> getCurrentTargets();
		SpriteStats* getMainTarget();

		UIBox background;
};