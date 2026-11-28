#pragma once
#include <vector>
#include <map>
#include <string>
#include "Ability.h"
#include "AniManager.h"
struct Ability;


struct Fighter {
	Fighter(std::string n,std::vector<std::string>, unsigned int bh, unsigned int bs, unsigned int bd, unsigned int ba,am::AniManager ani, std::map<std::string,Ability> m,unsigned int xp);
	Fighter();

	am::AniManager animation_manager;

	std::vector<std::string> battle_flavour_text;
	std::string name;

	unsigned int baseHp;

	unsigned int baseStam;

	unsigned int baseDefence;

	unsigned int baseAttack;

	unsigned int xp;

	std::map<std::string,Ability> moveset;

};