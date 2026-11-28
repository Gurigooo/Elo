#pragma once
#include <string>
#include <iostream>
#include <functional>
#include <SFML/Graphics.hpp>
#include <map>
struct Level {
	int xp = 0;
	int curr_level = 1;
	int next_level_cap = 10;
	static Level& getIn() {
		static Level ins;
		return ins;
	}
	Level(Level const&) = delete;
	void operator=(Level const&) = delete;
	void add_xp(int xp) {
		this->xp += xp;
	}
	bool check_if_levelled() {
		if (xp >= next_level_cap) {
			xp -= next_level_cap;
			next_level_cap = next_level_cap + (next_level_cap * 1.5);
			curr_level++;
			return true;
		}
		else return false;
	}
private:
	Level() {};
};
inline Level& xp_holder = Level::getIn();

struct EventHolder {
	static EventHolder& getIn() {
		static EventHolder ins;
		return ins;
	}
	EventHolder(EventHolder const&) = delete;
	void operator=(EventHolder const&) = delete;

	 std::optional<sf::Event> global_events;
	 bool should_be_reset = false;
	 sf::Event getValue() {
		 should_be_reset = true;
		 return global_events.value();
	 }
	 void reset() {
		 should_be_reset = false;
		 global_events.reset();
	 }
private:
	EventHolder() {};
};

inline EventHolder& event_container = EventHolder::getIn();



inline float TEXT_SPEED = .5;
inline unsigned int FRAME_RATE = 60;
inline unsigned int WINDOW_WIDTH = 640;
inline unsigned int WINDOW_HEIGHT = 360;
inline float maintain_scale = 10;

inline sf::Texture error_texture("assets/spritesheets/error_texture.png");
inline const std::string ENTITY_FILE_DIR = "assets/EntityDefinitions/entities.json";

////// ALL ASSETS USED IN GAME

enum class TEXTURE_NAMES {
	SCHOOL = 0,
	PLAYER_WALK,
	JOHN_IDLE,
	BATTLE_ICONS,
	NONE
};
enum class FONT_NAMES {
	MENU,
	MENU2,
	TALKING
};
enum class ANIMATION_NAMES {
	JOHN_BATTLE,
	PLAYER_OVERWORLD
};
enum ABILITYSIZE {
	SINGLE,
	MULTI,
	AOE
};
enum class EffectFactorType {
	DEFENCE,
	ATTACK,
	HP,
	STAMINA,
	TURN,
	ABILITY,
	NONE
};
inline std::unordered_map<TEXTURE_NAMES, std::string> name_to_filename_textures = {
			{TEXTURE_NAMES::PLAYER_WALK,"spritesheets/mc-move.png"},
			{TEXTURE_NAMES::JOHN_IDLE,"spritesheets/idle-john.png"},
			{TEXTURE_NAMES::SCHOOL,"Rooms/school-tileset.png"},
			{TEXTURE_NAMES::BATTLE_ICONS,"spritesheets/battle-icons.png"}
};
inline std::unordered_map<FONT_NAMES, std::string> name_to_filename_fonts = {
	{FONT_NAMES::MENU,"fonts/menu.ttf"},
	{FONT_NAMES::MENU2,"fonts/menu2.ttf"},
	{FONT_NAMES::TALKING,"fonts/talking.ttf"}
};

inline std::unordered_map<ANIMATION_NAMES, std::string> name_to_filename_animation = {
	{ANIMATION_NAMES::JOHN_BATTLE,"Animation/john_battle.json"},
	{ANIMATION_NAMES::PLAYER_OVERWORLD,"Animation/player_overworld.json"}
};
inline std::vector<std::string> items_to_load = {"Tilesets/battle_icons.json" };
////// ALL ASSETS USED IN GAME



enum class ABILITYPLACE {
	ROOT,
	TECHINQUE
};


enum class MenuState {
	NONE,
	CHOOSING,
	SELECTING,
	FINISHED
};
enum Rate {
	CLOSE = -3,
	STILL = 0,
	OPEN = 3
};
enum class SpriteEffectPlace{
	CENTER,
	TOPLEFT,
};

inline std::unordered_map<ABILITYPLACE, std::string> abilityPlaceString = {
			{ABILITYPLACE::TECHINQUE, "Tech"}
};



