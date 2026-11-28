#include "EffectFactor.h"
EffectFactor::EffectFactor(std::string name, int duration, EffectFactorType type, bool isBuff){
	this->name = name;
	this->duration = duration;
	this->curr_duration = duration;
	this->type = type;
	this->isBuff = isBuff;
}
void EffectFactor::decrementDuration(){
	this->curr_duration--;
}
void EffectFactor::reset() {
	curr_duration = duration;
}
void EffectFactor::cleanse() {
	this->curr_duration = -1;
}
std::string EffectFactor::getEffectSprite(){
	return effect_sprites[type][isBuff];
}
float EffectFactor::getEffectFloat(){
	return effect_numbers[type][isBuff];
}
bool EffectFactor::operator<(const EffectFactor& obj){
	return this->curr_duration > obj.curr_duration;
}


