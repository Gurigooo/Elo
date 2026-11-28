#pragma once
#include <string>
#include <map>
#include "GlobalEntities.h"
#include <SFML/Graphics.hpp>



struct EffectFactor {
	bool isBuff = 0;
	EffectFactorType type = EffectFactorType::NONE;

	std::string name = "undefined";
	int duration = 0;
	int curr_duration = 0;


	EffectFactor(std::string name, int duration, EffectFactorType type, bool isBuff);


	void decrementDuration();
	void reset();
	void cleanse();
	std::string getEffectSprite();
	float getEffectFloat();

	bool operator<(const EffectFactor& obj);


   static inline std::map<EffectFactorType, std::array<std::string,2>> effect_sprites = {
  {EffectFactorType::DEFENCE,{"DefenceDown","DefenceUp"}},
  {EffectFactorType::ATTACK,{"AttackDown","AttackUp"}},
  {EffectFactorType::TURN,{"TurnDown","TurnUp"}},
  {EffectFactorType::ABILITY,{"LockAbil",""}}
	};

   static inline std::map<EffectFactorType, std::array<float, 2>> effect_numbers = {
  {EffectFactorType::DEFENCE,{0.33f,-0.2f}},
  {EffectFactorType::ATTACK,{0.2f,-0.15f}},
   };
};
