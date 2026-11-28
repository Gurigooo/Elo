#pragma once
#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
namespace am {
	class AniManager {
	private:
		// pixel size for each sprite(ASSUMES CONSTANT SIZE FOR ALL SPRITES FOR A GIVEN ANIMANAGER INSTANCE)
		int size_per_sprite;
		std::map<std::string, sf::Texture> texture_names;
		std::map<std::string, std::string> sprites_sheets;
		std::map <std::string, sf::Vector2i> animation_line;
		std::map<std::string, int> frames_per_second;


		// will update as animation happens
		std::string curr_animation = "";
		unsigned int curr_point = 0;
		unsigned int timer = 0;
		void reset();
	public:
		~AniManager();
		AniManager();
		void setSpriteSize(int);
		bool doAnimation(std::string, sf::Sprite*);
		bool doAnimation(std::string, std::string, sf::Sprite*);

		void preemptAnimation(std::string);
		bool checkIfFinished();

		void addTexture(std::string, sf::Texture&);
		void setAnimation(std::string, std::string, sf::Vector2i animation_line_info, int delay);
	};
}