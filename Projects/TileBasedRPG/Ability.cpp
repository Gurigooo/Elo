#include "Ability.h"


Ability::Ability(std::string n, std::string d, ABILITYPLACE menu_category, bool r, bool e, unsigned int stamCost, std::string a,
	ABILITYSIZE s,std::function< std::vector<std::string> (SpriteStats*, std::vector<SpriteStats*>)> ae) :
	abilityName(n), abilityDesc(d), menuPlace(menu_category), targetRequired(r), targetEnemy(e),
	staminaCost(stamCost), size(s), abilityAni(a), effect(ae) {

}

Ability::Ability(std::string n, std::string d, ABILITYPLACE menu_category, bool r, bool e, unsigned int stamCost,std::string a ,ABILITYSIZE s, std::function<std::vector<std::string>()> ae) :
	abilityName(n), abilityDesc(d), menuPlace(menu_category), targetRequired(r), targetEnemy(e),
	staminaCost(stamCost), size(s), abilityAni(a), test_effect(ae) {

}

Ability::Ability() {
	abilityName = "ERROR";
	abilityDesc = "ERROR";
	menuPlace = ABILITYPLACE::ROOT;
	targetRequired = false;
	targetEnemy = false;
	staminaCost = 0;
	size = ABILITYSIZE::SINGLE;
	effect = [](SpriteStats* u, std::vector<SpriteStats*>) {
		return std::vector<std::string> {"ERROR"};
		};

}
