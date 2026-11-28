#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <functional>
#include "SpriteStats.h"
#include "GlobalEntities.h"

class SpriteStats;

struct Ability {

	Ability(std::string n, std::string d, ABILITYPLACE,bool r, bool e, unsigned int stamCost,std::string, ABILITYSIZE s, std::function<std::vector<std::string>(SpriteStats*, std::vector<SpriteStats*>)> ae);
	Ability(std::string n, std::string d, ABILITYPLACE, bool r, bool e, unsigned int stamCost, std::string,ABILITYSIZE s, std::function<std::vector<std::string>()> ae);
	Ability();
	

	std::string abilityName;
	std::string abilityDesc;
	std::string abilityAni;
	ABILITYPLACE menuPlace;
	bool targetRequired;
	bool targetEnemy;

	unsigned int staminaCost;
	ABILITYSIZE size;

	std::function<std::vector<std::string>(SpriteStats*, std::vector<SpriteStats*>)> effect;

	std::function<std::vector<std::string>()> test_effect;

};