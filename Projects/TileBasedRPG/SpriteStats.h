#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <functional>
#include <tuple>
#include "Fighter.h"
#include "GlobalEntities.h"
#include "EffectFactor.h"
struct Fighter;

class SpriteStats {
public:
	void draw(sf::RenderWindow&);
	SpriteStats(bool,Fighter);
	SpriteStats();
	~SpriteStats();
	bool ally;
	bool isActing = false;
	Fighter* base;

	int getHP();
	int getStamina();
	int getAttack();
	int getDefence();

	sf::Sprite sprite;
	
	// to show attack effects and targets. (TODO)
	std::map<SpriteEffectPlace, sf::Sprite> effects = {};

	// for buffs and debuffs (TODO)



	// should probably be its own object that handles this. 
	std::vector<EffectFactor> buff_and_debuff = {};
	void add_duration_effect(EffectFactor);
	//
	sf::Sprite* getSprite();
	
	void recalculate_stats();
	void start_turn();

	void setBaseHP(int);
	void setBaseStamina(int);
	void setBaseAttack(int);
	void setBaseDefence(int);

	int changeHealthAbs(int);
	int changeAttackAbs(int);
	int changeDefenceAbs(int);
	int changeStaminaAbs(int);
	
	int changeHealth(float);
	int changeAttack(float);
	int changeDefence(float);
	int changeStamina(float);

	void setPosition(sf::Vector2f);
	void setPosition(int, int);

	int action_point = 0; // actual action points
	bool operator<(const SpriteStats*) const;
	bool operator>(const SpriteStats*) const;
	bool operator==(const SpriteStats*) const;
	int id;
private:

	int stamina;
	int hp;
	
	int max_hp;
	int max_stamina;
	int atk;

	int defence;

	int findNumOf(SpriteEffectPlace);
};
