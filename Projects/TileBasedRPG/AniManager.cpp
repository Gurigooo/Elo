#include "AniManager.h"

namespace am {
	AniManager::AniManager() {
		this->size_per_sprite = 0;
		this->sprites_sheets = {};
		this->animation_line = {};
		this->frames_per_second = {};
		this->texture_names = {};
	}

	void AniManager::addTexture(std::string n, sf::Texture& t) {
		this->texture_names.emplace(n, t);

		std::cout << n << " name of tex" << &t << "check tex loc\n";
	};

	void AniManager::setSpriteSize(int s_p_s) {
		this->size_per_sprite = s_p_s;
	}
	AniManager::~AniManager() {
	}

	void AniManager::reset() {
		curr_point = 0;
		timer = 1;
	}


	void AniManager::preemptAnimation(std::string new_animation)
	{
		curr_animation = new_animation;
		reset();
	}

	bool AniManager::checkIfFinished() {
		return (curr_point >= animation_line[curr_animation].x);
	}

	bool AniManager::doAnimation(std::string command, std::string def, sf::Sprite* s) {
		if (command == "HOLD") {
			if (curr_animation == "") {
				curr_animation = def;
			}
			reset();

			return doAnimation(curr_animation, s);
		}
		else if (command == "CONTINUE") {
			if (curr_animation == "") {
				curr_animation = def;
			}
			return doAnimation(curr_animation, s);
		}
		else {
			return false;
		}
	}
	bool AniManager::doAnimation(std::string animation_name, sf::Sprite* sprite) {

		if (sprites_sheets.find(animation_name) != sprites_sheets.end()) {
			// checks for changing animations
			if (animation_name != curr_animation) { reset(); curr_animation = animation_name; }

			if (&sprite->getTexture() != &texture_names[sprites_sheets[animation_name]])
				sprite->setTexture(texture_names[sprites_sheets[animation_name]]);

			//


			// work out next frame
			int calc_point = curr_point % animation_line[animation_name].x;
			sf::IntRect newFrame = sf::IntRect({ (calc_point * size_per_sprite),animation_line[animation_name].y * size_per_sprite }, { size_per_sprite,size_per_sprite });
			//


			// move counter up for next animation call(unsigned to prevent a (admittedly almost impossible) integer overflow complications)
			if (timer % frames_per_second[animation_name] == 0) {
				curr_point++;
			}
			timer++;
			//
			sprite->setTextureRect(newFrame);
		}
		else {
			return false;
		}
	}


	void AniManager::setAnimation(std::string animation_name, std::string texture, sf::Vector2i animation_line_info, int delay) {

		this->sprites_sheets.emplace(animation_name, texture);
		this->animation_line.emplace(animation_name, animation_line_info);
		this->frames_per_second.emplace(animation_name, delay);
	}
}