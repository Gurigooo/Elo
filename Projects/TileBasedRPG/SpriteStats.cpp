#include "SpriteStats.h"
#include <iostream>

sf::Sprite* SpriteStats::getSprite() {
	return &sprite;
}
void SpriteStats::add_duration_effect(EffectFactor ef)
{
	for (auto& b_d : buff_and_debuff) {
		if (b_d.name == ef.name) {
			b_d.reset();
			goto skip_adding;
		}
	}

	buff_and_debuff.emplace_back(ef);


	skip_adding:
	std::sort(buff_and_debuff.begin(), buff_and_debuff.end());

	this->recalculate_stats();
}
SpriteStats::SpriteStats(bool side, Fighter f)
: sprite(error_texture){
	this->ally = side;
	this->base = new Fighter(f);

	this->setBaseAttack(this->base->baseAttack);
	this->setBaseDefence(this->base->baseDefence);
	this->setBaseHP(this->base->baseHp);
	this->setBaseStamina(this->base->baseStam);
}

SpriteStats::SpriteStats() : sprite(error_texture){
	this->ally = 0;
	this->base = new Fighter();

	this->setBaseAttack(this->base->baseAttack);
	this->setBaseDefence(this->base->baseDefence);
	this->setBaseHP(this->base->baseHp);
	this->setBaseStamina(this->base->baseStam);

}
SpriteStats::~SpriteStats() {
	delete base;

}
//getters
int SpriteStats::getHP() {
	return this->hp;

}
int SpriteStats::getStamina() {
	return this->stamina;
}
int SpriteStats::getAttack() {
	return this->atk;
}
int SpriteStats::getDefence() {
	return this->defence;
}
// setters 
void SpriteStats::setBaseHP(int hp) {
	this->max_hp = hp;
	this->hp = hp;
}
void SpriteStats::setPosition(sf::Vector2f pos_vector) {
	this->sprite.setPosition(pos_vector);
}
void SpriteStats::setPosition(int x, int y) {
	this->sprite.setPosition(sf::Vector2f((float)x, (float)y));
}
void SpriteStats::setBaseStamina(int stamina) {
	this->max_stamina = stamina;
	this->stamina = stamina;
}
void SpriteStats::setBaseAttack(int attack) {
	this->atk = attack;
}
void SpriteStats::setBaseDefence(int defence)
{

	this->defence = defence;
}

void SpriteStats::start_turn() {
for (auto& countdown_duration : buff_and_debuff) countdown_duration.decrementDuration();
}

void SpriteStats::recalculate_stats() {
	defence = base->baseDefence;
	atk = base->baseAttack;
	max_hp = base->baseHp;
	max_stamina = base->baseStam;

	for (auto& effects : buff_and_debuff) {
		if (effects.type == EffectFactorType::DEFENCE) {
			changeDefence(effects.getEffectFloat());
		}
		else if (effects.type == EffectFactorType::ATTACK) {
			changeAttack(effects.getEffectFloat());
		}
	}
}

void SpriteStats::draw(sf::RenderWindow& window)
{
	window.draw(this->sprite);
	auto spriteBoundingBox = this->sprite.getGlobalBounds();
	for (std::pair<SpriteEffectPlace, sf::Sprite> effect: effects) {
		int count = 0;
		if (effect.first == SpriteEffectPlace::CENTER) {
			effect.second.setPosition(spriteBoundingBox.getCenter());
			window.draw(effect.second);
		}
		else if (effect.first == SpriteEffectPlace::TOPLEFT) {
			effect.second.setPosition(spriteBoundingBox.position);
			window.draw(effect.second);
		}
	}
}

int SpriteStats::changeHealthAbs(int hp)
{
	int prev_hp = this->hp;


	this->hp -= hp;

	if (hp > max_hp) hp = max_hp;

	return std::abs(prev_hp - this->hp);
}
int SpriteStats::changeAttackAbs(int atk)
{	
	int prev_atk = atk;
	this->atk -= atk;
	if (this->atk < 0) {
		this->atk = 0;
	}

	return std::abs(prev_atk - this->atk);
}
int SpriteStats::changeDefenceAbs(int def)
{
	int prev_def = this->defence;
	this->defence -= def;
	if (this->defence < 0) this->defence = 0;

	return std::abs(prev_def - this->defence);
}
int SpriteStats::changeStaminaAbs(int stam)
{

	int prev_stam = this->stamina;
	this->stamina -= stam;
	// will have to change accomodate abilities
	if (this->stamina < 0) {
		this->stamina = 0;
	}
	if (stamina > max_stamina) { stamina = max_stamina; }

	return std::abs(prev_stam - this->stamina);

}

int SpriteStats::changeHealth(float hp_percent){
	int hp_to_change = (int)(base->baseHp * hp_percent);
	return changeHealthAbs(hp_to_change);
}
int SpriteStats::changeAttack(float attack_percent){
	int attack_to_change = (int)(base->baseAttack * attack_percent);
	return changeAttackAbs(attack_to_change);
}
int SpriteStats::changeDefence(float defence_percent){
	int defence_to_change = (int)(base->baseDefence * defence_percent);
	return changeDefenceAbs(defence_to_change);
}
int SpriteStats::changeStamina(float stamina_percent){
	int stamina_to_change = (int)(base->baseStam * stamina_percent);
	return changeStaminaAbs(stamina_to_change);
}

bool SpriteStats::operator<(const SpriteStats* other) const {
	return this->action_point < other->action_point;
}
bool SpriteStats::operator>(const SpriteStats* other) const {
	return this->action_point > other->action_point;
}
bool SpriteStats::operator==(const SpriteStats* other)const {
	return this->id == other->id;
}

int SpriteStats::findNumOf(SpriteEffectPlace area)
{
	int count = 0;
	for (auto i : effects) {
		if (i.first == area) {
			count++;
		}
	}
	return count;
}
