#include "PlayerCard.h"

PlayerCard::PlayerCard() :
	ally_name(*global_resource_manager.getFont(FONT_NAMES::MENU2), ""), hp(*global_resource_manager.getFont(FONT_NAMES::MENU), "HP: "), hp_amount(*global_resource_manager.getFont(FONT_NAMES::MENU), ""),
	stamina(*global_resource_manager.getFont(FONT_NAMES::MENU), "STA: "), stamina_amount(*global_resource_manager.getFont(FONT_NAMES::MENU), "") {

}

PlayerCard::PlayerCard(SpriteStats* ally,sf::Vector2f pos) : 
ally_name(*global_resource_manager.getFont(FONT_NAMES::MENU2), ""), hp(*global_resource_manager.getFont(FONT_NAMES::MENU), "HP: "), hp_amount(*global_resource_manager.getFont(FONT_NAMES::MENU), ""),
stamina(*global_resource_manager.getFont(FONT_NAMES::MENU),"STA: "),stamina_amount(*global_resource_manager.getFont(FONT_NAMES::MENU),"") ,player(ally){
	this->position = pos;
	this->player = ally;
	setup();
}

void PlayerCard::setup() {
	player_card.setPosition({ 0.0f,0.0f });
	player_card.setSize({ PLAYERCARDWIDTH,PLAYERCARDHEIGHT });
	
	maintainTextScale(hp, BIGTEXT);
	maintainTextScale(stamina, BIGTEXT);

	stamina.setOrigin(stamina.getLocalBounds().getCenter());
	stamina.setPosition({ PLAYERCARDHEADERCOLUMNSTAMINA,PLAYERSTAMINAROW });

	hp.setOrigin(hp.getLocalBounds().getCenter());
	hp.setPosition({ floor(PLAYERCARDHEADERCOLUMNHP),PLAYERHPROW });

	ally_name.setString((this->player->base->name));
	
	maintainTextScale(ally_name, 32);
	ally_name.setOutlineColor(sf::Color::Black);
	ally_name.setOutlineThickness(4);

	if (player_card.getSize().x <= ally_name.getGlobalBounds().size.x) {
		float scaler = player_card.getSize().x / ally_name.getGlobalBounds().size.x;
		ally_name.scale({ scaler,scaler });
	}

	ally_name.setOrigin(ally_name.getLocalBounds().getCenter());
	ally_name.setPosition({ float(PLAYERCARDWIDTH * 0.5),0 });

	hp_amount.setString(std::to_string(player->getHP()) + "/" + std::to_string(player->base->baseHp));
	stamina_amount.setString(std::to_string(player->getStamina()) + "/" + std::to_string(player->base->baseStam));

	if (player->base->baseStam > 99) maintainTextScale(stamina_amount, SMALLTEXT);
	else maintainTextScale(stamina_amount, BIGTEXT);
	if (player->base->baseHp > 99) maintainTextScale(hp_amount, SMALLTEXT);
	else maintainTextScale(hp_amount,BIGTEXT);

	hp_amount.setOrigin(hp_amount.getLocalBounds().getCenter());
	hp_amount.setPosition({ hp.getGlobalBounds().position.x + hp.getGlobalBounds().size.x + hp_amount.getGlobalBounds().size.x / 2 ,PLAYERHPROW });

	stamina_amount.setOrigin(stamina_amount.getLocalBounds().getCenter());
	stamina_amount.setPosition({ stamina.getGlobalBounds().position.x + stamina.getGlobalBounds().size.x + stamina_amount.getGlobalBounds().size.x / 2 ,PLAYERSTAMINAROW });

	move(this->position);

}
void PlayerCard::change_player_card_content(SpriteStats* user,sf::Vector2f position) {
	this->player = user;
	this->position = position;
	setup();
}

void PlayerCard::move(sf::Vector2f& amount) {

	player_card.move(amount);
	ally_name.move(amount);
	hp.move(amount);
	hp_amount.move(amount);
	stamina.move(amount);
	stamina_amount.move(amount);
}

void PlayerCard::maintain_effect_info() {
	effect_box_transparency += effect_box_transparency_inc;
	effect_box_transparency = std::clamp(effect_box_transparency, 0, 255);

	effect_box_transparency_inc = (effect_box_transparency >= 255 || effect_box_transparency <= 0) ?
		effect_box_transparency_inc * -1 : effect_box_transparency_inc;

	effect_draw_icons.clear();

	int x_pos_keeper = 0;

	for (auto effect_icons : player->buff_and_debuff) {

		sf::Sprite sprite_to_draw = global_resource_manager.getItem(effect_icons.getEffectSprite());
		sprite_to_draw.setPosition({ position.x + (x_pos_keeper * sprite_to_draw.getGlobalBounds().size.x / 2),
			position.y + PLAYERCARDHEIGHT - sprite_to_draw.getGlobalBounds().size.y / 2 });

		if (effect_icons.curr_duration == 0) sprite_to_draw.setColor(sf::Color(255, 255, 255, effect_box_transparency));
		if (effect_icons.curr_duration >= 0) {
			effect_draw_icons.push_back(sprite_to_draw);
			x_pos_keeper++;
		}

	}
}
void PlayerCard::update() {

	// shows the buffs / debuffs
	maintain_effect_info();

	hp_amount.setString(std::to_string(player->getHP()) + "/" + std::to_string(player->base->baseHp));
	stamina_amount.setString(std::to_string(player->getStamina()) + "/" + std::to_string(player->base->baseStam));
	ally_name.setString(player->base->name);

	if (player->getHP() < player->base->baseHp / 2)
		hp_amount.setFillColor(sf::Color::Yellow);
	else if (player->getHP() >= 0 && player->getHP() < player->base->baseHp * 0.1)
		hp_amount.setFillColor(sf::Color(255, 165, 0));
	else if (player->getHP() <= 0)
		hp_amount.setFillColor(sf::Color::Red);
	else
		hp_amount.setFillColor(sf::Color::White);

}

void PlayerCard::draw(sf::RenderWindow& window) {
	player_card.draw(window);
	window.draw(ally_name);
	window.draw(hp);
	window.draw(hp_amount);
	window.draw(stamina);
	window.draw(stamina_amount);

	for (sf::Sprite sprite : effect_draw_icons) {
		window.draw(sprite);
	}

}
