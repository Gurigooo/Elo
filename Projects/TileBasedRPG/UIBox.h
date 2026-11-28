#pragma once
#include "SFML/Graphics.hpp"
#include <vector>
#include <iostream>
#include <cmath>
#include "GlobalEntities.h"
#include "ResourceCentre.h"
#include <memory>

class UIBox {
private:
	std::string name_of_item_being_used = "UIBase";
	std::vector<sf::IntRect> corners;
	std::vector<sf::IntRect> x_sides;
	std::vector<sf::IntRect> y_sides;
	sf::IntRect center;
	std::vector<sf::Sprite> box;
	
	sf::Vector2f currSize;
	sf::Vector2f currPos;

	public:
		bool hide;
		void showUI();
		void hideUI();
		bool animate(float h);

		float animation_counter = 0;
		Rate rate = Rate::STILL;
		float position_holder = 0;

		UIBox();
		std::vector<sf::Sprite> getBox() const;
		void updateUIBox(sf::Vector2f,sf::Vector2f);
		void move(sf::Vector2f);
		void setPosition(sf::Vector2f);
		sf::Vector2f getPosition();

		void setSize(sf::Vector2f);
		sf::Vector2f getSize();

		void draw(sf::RenderWindow& window);
};

