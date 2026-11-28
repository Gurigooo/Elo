#include "Fighter.h"

// FOR ENEMIES
Fighter::Fighter(std::string n, std::vector<std::string> battle_f,unsigned int bh, unsigned int bs, unsigned int bd, 
	unsigned int ba,am::AniManager ani, std::map<std::string,Ability> m,unsigned int xp = 0) :
	name(n), baseHp(bh), baseStam(bs), baseDefence(bd), baseAttack(ba) {
	this->moveset = m;
	this->xp = xp;
	animation_manager = ani;
	battle_flavour_text = battle_f;

}

Fighter::Fighter() {
	name = "ERROR";
	baseHp = 1;
	baseStam = 1;
	baseAttack = 1;
	baseDefence = 1;
	moveset = std::map<std::string,Ability>{};
	animation_manager = am::AniManager();
	xp = 0;
	battle_flavour_text = {};
}
