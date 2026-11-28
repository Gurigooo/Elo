#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <sstream>
#include <string>
#include <iterator>

#include "GlobalEntities.h"
#include "ResourceCentre.h"

#include "Fighter.h"
#include "Ability.h"


inline void maintainTextScale(sf::Text& text_object,int font_size) {
	text_object.setCharacterSize(font_size * maintain_scale);
	text_object.setScale({ 1 / maintain_scale,1 / maintain_scale });
}

inline bool isVowel(char letter) {
	std::string vowels = "aeiou";
	return (vowels.find(tolower(letter)) != std::string::npos);

}
inline double findRandomDouble(double min, double max) {

	double x = min + (double)rand() * (max - min) / (double)RAND_MAX;
	return x;

};
inline int findRandomInt(int min, int max) {
	int x = min + rand() % max;
	return x;
}

inline int equation(int attack, int defence, float damageBonus, float gr) {
	double x = (((double)attack / (double)defence) * (gr + damageBonus) * (findRandomDouble(1, 2)));
	
	return (int)x;
}

// FOR NOW using functional programming for each individual ability and making ability objects

inline std::vector<std::string> stringsplitter(std::string split, char delim) {
	std::vector<std::string> finish;

	std::istringstream str(split);

	std::string temp;
	while (getline(str, temp, delim)) {
		finish.push_back(temp);
	}

	return finish;
}



inline std::map<std::string, Ability> items = {

};

inline std::map<std::string, Ability> abilities = {
		{"Attack",
			Ability(
				"Attack", // name of ability
				"...Attacks", // description of ability
				ABILITYPLACE::ROOT, // where the ability is 
				true, // target required(used for choosing target/s)
				true, // whether it should default enemy or player
				0, // stamina cost
				"Attack",// which animaition to use
				ABILITYSIZE::SINGLE, // what type of targetting
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
					int change = target->changeHealthAbs(equation(user->getAttack(), target->getDefence(), 1.0f, 1.0f));
					to_return.push_back(target->base->name + " loses " + std::to_string(change) + " HP.");
					}
					return to_return;
				}
			)
		}, // attack
		{"Rest",
			Ability(
				"Rest"/*name*/,
				"Restores Stamina but reduces defence"/*description*/,
				ABILITYPLACE::ROOT/*menu place*/,
				false/*target required?*/,
				false/*default enemy*/,
				0/*stamina cost*/,
				"Sleep",// which animation to use
				ABILITYSIZE::SINGLE/*how many people does it affect*/,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					int change = user->changeStamina(-0.5f);
					to_return.push_back(user->base->name + " gains " + std::to_string(change) + " stamina.");
					user->add_duration_effect(EffectFactor("Rest", 0, EffectFactorType::DEFENCE, false));
					to_return.push_back(user->base->name + " can no longer defend themself while they sleep");
					return to_return;
					
				}
			)
		},
		{"SBoost",
			Ability(
				"Sporty Boost",
				"Increases Attack",
				ABILITYPLACE::TECHINQUE,
				true,
				false,
				3,
				"Affect",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
						target->add_duration_effect(EffectFactor("SBoost",1,EffectFactorType::ATTACK,true));
						to_return.push_back(target->base->name + " attack increases.");
					}
					return to_return;
				}
				)
		},
		{"Dunk",
			Ability(
				"Dunk",
				"Attack and lower Attack of target",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				5,
				"Attack",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
						int change = target->changeHealthAbs(equation(user->getAttack(), target->getDefence(), 0.9f, 1.0f));
						to_return.push_back("It hits " + target->base->name + " at terminal velocity causing a HP loss of " + std::to_string(change));
						target->add_duration_effect(EffectFactor("Dunk", 1, EffectFactorType::ATTACK, false));
						to_return.push_back(target->base->name + " 's attack is reduced");
				}
					return to_return;
				}
			)
		},
		{"Score",
			Ability(
				"Score",
				"Attacks and lowers Defence",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				5,
				"Attack",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{	std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
						int change = target->changeHealthAbs(equation(user->getAttack(), target->getDefence(), 0.9f, 1.0f));
						to_return.push_back("The ball hits " + target->base->name + " causing " + std::to_string(change) + " points of damage.");
						target->add_duration_effect(EffectFactor("Score", 1, EffectFactorType::DEFENCE, false));
						to_return.push_back(target->base->name + " 's defence is reduced");
					}

					return to_return;
				}
			)
		},
		{"LSup",
			Ability(
				"Liquid Surprise",
				"Random Ability is locked",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				10,
				"Affect",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
						target->add_duration_effect(EffectFactor("LSup", 2, EffectFactorType::ABILITY, false));
						to_return.push_back("EWW. (X Ability is locked)");
					}
					return to_return;
				}
			)
		},
		{"Intimidate",
			Ability(
				"Intimidate",
				"Targets all with a chance to prevent targets to not attack",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				5,
				"Affect",
				ABILITYSIZE::AOE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
						if (findRandomInt(1, 6) == 1) {
							target->add_duration_effect(EffectFactor("Intimidate", 0, EffectFactorType::TURN, false));
							to_return.push_back(target->base->name + " is so terrified that they try to find the flee button instead of attacking");
						}
						else {
							to_return.push_back(target->base->name + " smugly laughes it off");
						}
				}
					return to_return;
				}
			)
		},
		{"MusMed",
			Ability(
				"Music Medley",
				"Attacks random targets 1-3 times",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				7,
				"Attack",
				ABILITYSIZE::AOE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (int i = 0; i < findRandomInt(1,3); i++) {
						int randint = findRandomInt(1,targets.size()) - 1;
						int change = targets[randint]->changeHealthAbs(equation(user->getAttack(), targets[randint]->getDefence(), 0.8f, 1.0f));

						to_return.push_back("One of the notes hit " + targets[randint]->base->name + " dealing " + std::to_string(change) + " damage");
					}
					return to_return;
				}
			)
		},
		{"RolD",
			Ability(
				"Roll The Dice",
				"Roll a Dice, (1-3) Greatly Reduce Attack (4-6) Greatly Increase Attack",
				ABILITYPLACE::TECHINQUE,
				false,
				false,
				2,
				"Affect",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					int randint = findRandomInt(1,6);
					user->add_duration_effect(EffectFactor("RolD", 1, EffectFactorType::ATTACK, randint > 3));					
					if (randint > 3)
						to_return.push_back(user->base->name + " wins the game and gains a bunch of attack.");
					else
						to_return.push_back(user->base->name + " loses the game and loses a bunch of attack.");
					return to_return;
				}
			)
		},
		{"Rejuv",
			Ability(
				"Rejuvinate",
				"Increases Stamina",
				ABILITYPLACE::TECHINQUE,
				true,
				false,
				10,
				"Affect",
				ABILITYSIZE::AOE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
					int change = target->changeStamina(-0.33f);
					to_return.push_back(target->base->name + " gains " + std::to_string(change) + " stamina.");
				}
					return to_return;
				}
			)
		},
		{"BullD",
			Ability(
				"Bulldoze",
				"Deals Lots of Damage to 1 person",
				ABILITYPLACE::TECHINQUE,
				true,
				true,
				20,
				"Attack",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> targets)  // effect(not sure if this will work lol)
				{
					std::vector<std::string> to_return = {};
					for (SpriteStats* target : targets) {
					int change = target->changeHealthAbs(equation(user->getAttack(),target->getDefence(),5.0f,1));
					to_return.push_back(target->base->name + " is thrown at nearby wall and loses " + std::to_string(change) + " HP.");
				}
					return to_return;
				}
			)
		},
		{"LOH",
			Ability(
				"Land On Heads",
				"Either Skips Next Turn or Gives an Two Extra Turn",
				ABILITYPLACE::TECHINQUE,
				false,
				false,
				25,
				"Affect",
				ABILITYSIZE::SINGLE,
				[](SpriteStats* user,std::vector<SpriteStats*> target) {
					std::vector<std::string> to_return = {};
					
					int h_or_t = findRandomInt(1,2);
					user->add_duration_effect(EffectFactor("LOH", h_or_t == 1 ? 1 : 0, EffectFactorType::TURN, h_or_t == 1));
					if (h_or_t == 2)
						to_return.push_back("The Coin lands on tails." + user->base->name + " proceeds to sulk in the corner and give up his next turn.");
					else if (h_or_t == 1)
						to_return.push_back("The Coin lands on heads." + user->base->name + " grins. The Coin grants two extra turns.");

					return to_return;
				}
			)
		}

		
};

inline std::map<std::string, Ability> returnMapMoves(std::string m)
{
	std::vector<std::string> eachMove = stringsplitter(m, ',');


	std::map<std::string, Ability> moves;

	for (std::string move : eachMove) {
		moves.emplace(move, abilities[move]);
	}

	return moves;
}

 //do Inheritence for extra stuff probably 



inline std::map<std::string, Fighter> players;
inline std::map<std::string, Fighter> fighters;
inline void level_up_players() {
	float multiplier = 2 * xp_holder.curr_level;
	for (auto& player : players) {
		player.second = Fighter(player.second.name, player.second.battle_flavour_text, player.second.baseHp + multiplier, player.second.baseStam + multiplier, player.second.baseDefence + multiplier, player.second.baseAttack + multiplier, player.second.animation_manager, player.second.moveset, player.second.xp);
	}
}
inline void init_fighters_temp() {
	players = {
	{"Leo",Fighter(
		"Leo",
		{"Leo flips his bat around"},
		25,
		15,
		10,
		5,
		*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
		returnMapMoves("Attack,Rest,SBoost,Score,Intimidate"),
		8/*xp*/
		)
	},
	{"Celeste",Fighter(
		"Celeste",
		{"Celeste looks unimpressed","Celeste tries leaving...but their isn't a button for that"},
		15,
		40,
		2,
		1,
		*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
		returnMapMoves("Attack,Rest,LSup,Rejuv,SBoost"),
		8/*xp*/
	)
	},
	{"Echo",Fighter(
		"Echo",
		{"Echo stretches out his arms and laughs forcefully","Echo throws a rose dramatically"},
		30,
		10,
		5,
		12,
		*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
		returnMapMoves("Attack,Rest,MusMed,BullD"),
		8/*xp*/
		)
	},
	};
	fighters = {
		   {"John", Fighter(
				   "Short John", // name of fighter
				   {"Short John admires a picture of Long John","John goes for a ball and misses"},
				   20, // hp
				   45, // stamina
				   2, // defence
				   6, // attack// Implement then maybe do csv/json stuff 
				   *global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				   returnMapMoves("Attack,Rest,SBoost,Dunk"),
				   5/*xp*/
				)
		},
		{"Long John",Fighter(
				"Long John"/*name*/,
				{"Long John measures himself up    AND YOU ... of course"},
				30/*hp*/,
				25/*stamina*/,
				2/*defence*/,
				4/*attack*/,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,SBoost,Score"),
				4/*xp*/

				)
		},
		{"Hivemind",Fighter(
				"Hivemind",
				{"Hivemind gets Short John to do a very little dance","Hivemind thinks about thinking"},
				100,
				20,
				1,
				5,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,SBoost,Score,Dunk"),
				25/*xp*/
			)
		},
		{"Slime",Fighter(
				"Obligatory Slime Enemy",
				{"Obligatory Slime Enemy tries being original. It failed"},
				15,
				15,
				5,
				3,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,LSup"),
				4/*xp*/
			)
		},
		{"Upperclassman",Fighter(
				"Upperclassman",
				{"Echo and Upperclassman hurl capes at eachother"},
				20,
				32,
				5,
				4,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,SBoost,Intimidate,MusMed"),
				12/*xp*/
			)
		},
		{"SaxMan",Fighter(
				"Sax-Man",
				{"Sax-Man begs for a higher paycheck"},
				15,
				30,
				7,
				5,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,MusMed,Rejuv"),
				15/*xp*/
			)
		},
		{"CasReg",Fighter(
				"Casino Regular",
				{"Casino Regular hits the slot machine, loses , then hits the slot machine"},
				30,
				25,
				10,
				2,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				abilities,
				14/*xp*/
			)
		},
		{"BigBoss",Fighter(
				"The Big Boss",
				{"The Big Boss orders a martini","The Big Boss poses for the camera"},
				50,
				20,
				3,
				10,
				*global_resource_manager.getAnimation(ANIMATION_NAMES::JOHN_BATTLE),
				returnMapMoves("Attack,Rest,RolD,LOH,Rejuv"),
				100/*xp*/

			)
		}

	};

}




// ^-- have function thats loads from  file


