#include "SelectMenu.h"

SelectMenu::SelectMenu(std::vector<SpriteStats*> enemies,std::vector<SpriteStats*> players){
	for (int i = 0; i < 4; i++) {
		sf::Text t(*global_resource_manager.getFont(FONT_NAMES::MENU));
		maintainTextScale(t, 20);
		options_text.push_back(t);
	}
	background.updateUIBox({ 0,0 }, {0,0});

	
	enemies_and_players.emplace(true, enemies);
	enemies_and_players.emplace(false, players);


}

void SelectMenu::resetMenu() {
	menu_curr_place = ABILITYPLACE::ROOT;
	menu_previous_place = ABILITYPLACE::ROOT;
	curr_action.reset();
	targets.clear();
	_options.clear();
	background.animation_counter = 0;
	pointer = 0;
	menu_animate_status = MenuState::NONE;
	background.hideUI();
}

bool SelectMenu::isNone() {
	if (menu_animate_status == MenuState::NONE)return true;
	return false;
}
bool SelectMenu::isChoosing() {
	if (menu_animate_status == MenuState::CHOOSING)return true;
	return false;
}
bool SelectMenu::isFinished() {
	if (menu_animate_status == MenuState::FINISHED) return true;
	return false;
}
bool SelectMenu::isSelecting() {
	if (menu_animate_status == MenuState::SELECTING)return true;
	return false;
}

void SelectMenu::startTargeting() {
	background.hideUI();
	if (curr_action.has_value()) {
		if (curr_action.value().targetRequired == false) {
			menu_animate_status = MenuState::FINISHED;
		}
		else {
			enemySide = curr_action.value().targetEnemy;
			target_pointer = 0;
			while (enemies_and_players[enemySide][target_pointer]->getHP() <= 0) target_pointer++;
			menu_animate_status = MenuState::SELECTING;
		}
		
	}
}
void SelectMenu::sort_options() {
	for (auto menu_part : _options) {
		
		std::sort(menu_part.second.begin(), menu_part.second.end(), 
			[](const std::variant< std::pair<Ability, bool>, ABILITYPLACE>& a, std::variant< std::pair<Ability, bool>, ABILITYPLACE>& b) {
				std::string first_string;
				std::string second_string;
				if (std::holds_alternative<std::pair<Ability, bool>>(a)) {
					first_string = std::get<std::pair<Ability, bool>>(a).first.abilityName;
				}
				else if (std::holds_alternative<ABILITYPLACE>(a)) {
					first_string = abilityPlaceString[std::get<ABILITYPLACE>(a)];
				}

				if (std::holds_alternative<std::pair<Ability, bool>>(b)) {
					second_string = std::get<std::pair<Ability, bool>>(b).first.abilityName;
				}
				else if (std::holds_alternative<ABILITYPLACE>(b)) {
					second_string = abilityPlaceString[std::get<ABILITYPLACE>(b)];
				}

				return first_string <= second_string;
		});
	}
		
}
void SelectMenu::setupMenu(SpriteStats* curr_unit) {

	background.setPosition({ curr_unit->getSprite()->getGlobalBounds().position + 
		sf::Vector2f{curr_unit->getSprite()->getGlobalBounds().size.x / 2,0}});

	background.setSize({SELECTMENUWIDTH_MINIMUM, SELECTMENUHEIGHT});

	// adds current units abilities to menu
	for (auto ability : curr_unit->base->moveset) {
		ABILITYPLACE first = ability.second.menuPlace;
		std::pair<Ability, bool> second = { ability.second,true };


		if (ability.second.staminaCost > curr_unit->getStamina())
				second = { ability.second,false };


		if (first != ABILITYPLACE::ROOT && _options.find(first) == _options.end()) {
			_options[ABILITYPLACE::ROOT].push_back(first);
		}
		_options[first].push_back(second);
	}
	//

	// sets some variables
	sort_options();
	menu_animate_status = MenuState::CHOOSING;
	updateText();
}

void SelectMenu::setPointerPosition() {
	if (pointer >= _options[menu_curr_place].size())
		pointer = _options[menu_curr_place].size() - 1;}

void SelectMenu::goForward() {
	// ths a variant variable
	auto ele = _options[menu_curr_place][pointer];

	if (std::holds_alternative<ABILITYPLACE>(ele)) {
		menu_previous_place = menu_curr_place;

		menu_curr_place = std::get<ABILITYPLACE>(ele);

	}else if(std::holds_alternative<std::pair<Ability,bool>>(ele)){
		if (std::get<std::pair<Ability, bool>>(ele).second) {
			curr_action = std::get<std::pair<Ability, bool>>(ele).first;
			startTargeting();
		}
		
	}
	setPointerPosition();
}

void SelectMenu::goBack() {
	menu_curr_place = menu_previous_place;
	setPointerPosition();
}


void SelectMenu::updateTargets() {
	if (curr_action.has_value()) {
		targets.clear();

		if (curr_action.value().size == ABILITYSIZE::AOE) {
			for (auto f : enemies_and_players[enemySide]) {
				if (f->getHP() > 0) {
					targets.push_back(f);
				}
			}
		}
		else if (curr_action.value().size == ABILITYSIZE::MULTI) {

		}
		else if (curr_action.value().size == ABILITYSIZE::SINGLE) {
			targets.push_back(enemies_and_players[enemySide].at(target_pointer));
		}
	}
}



void SelectMenu::updateText() {
	// variant variable
	int start = std::max(0, (int) (pointer + 1 - options_text.size()));
	std::string option_as_a_string;
	for (sf::Text& reset : options_text) {
		reset.setString("");
	}
	
	
	for (int i = 0; i < std::min(options_text.size(),_options[menu_curr_place].size()); i++) {

		auto option = _options[menu_curr_place][i + start];
		if (std::holds_alternative<ABILITYPLACE>(option)) {
			option_as_a_string = abilityPlaceString[std::get<ABILITYPLACE>(option)];
			options_text[i].setString(option_as_a_string);

			options_text[i].setFillColor(sf::Color::White);
		}
		else if (std::holds_alternative<std::pair<Ability, bool>>(option)) {
			auto ability_with_bool = std::get<std::pair<Ability, bool>>(option);
			option_as_a_string = ability_with_bool.first.abilityName;
			options_text[i].setString(option_as_a_string);
		
			if (ability_with_bool.second == false) {
				options_text[i].setFillColor(sf::Color(211, 211, 211, 155));
			}
			else {
				options_text[i].setFillColor(sf::Color::White);
			}
		}


		if (i + start == pointer) {
			options_text[i].setFillColor(sf::Color::Yellow);
		}
		
		
		float max_width = 0;
		for (int i = 0; i < options_text.size(); i++) {
			if (options_text[i].getGlobalBounds().size.x > max_width)max_width = options_text[i].getGlobalBounds().size.x;
		}

		background.setSize({SELECTMENUWIDTH_MINIMUM + max_width, background.getSize().y});
		
		

		for (int i = 0; i < options_text.size(); i++) {
			options_text[i].setPosition({
					background.getPosition().x + (float)(background.getSize().x * 0.95 - options_text[i].getGlobalBounds().size.x),
					background.getPosition().y + (float)(background.getSize().y * (i * (1 / (options_text.size() + 0.02)))) });

		}
			
	}
}
void SelectMenu::update() {
	if(background.animate(SELECTMENUHEIGHT))
		updateText();


	if (!(event_container.global_events.has_value())) return;
	
	if (const auto* isReleased = event_container.getValue().getIf<sf::Event::KeyReleased>()) {
		keyIsDown = false;
	}

	if (keyIsDown)return;
	
	
	if (const auto isPressed = event_container.getValue().getIf<sf::Event::KeyPressed>()) {
		keyIsDown = true;


		if (menu_animate_status == MenuState::CHOOSING) {
			if (isPressed->code == sf::Keyboard::Key::W) {
				pointer = (pointer + _options[menu_curr_place].size() - 1) % _options[menu_curr_place].size();
			}
			else if (isPressed->code == sf::Keyboard::Key::S) {
				pointer = (pointer + 1) % _options[menu_curr_place].size();
			}
			else if (isPressed->code == sf::Keyboard::Key::Enter) {
				goForward();
			}
			else if (isPressed->code == sf::Keyboard::Key::Backspace) {
				goBack();
			}
		}

		else if (menu_animate_status == MenuState::SELECTING) {
			// move up
			if (isPressed->code == sf::Keyboard::Key::W) {
				pointer_fixer_1:
				target_pointer = (target_pointer + enemies_and_players[enemySide].size() - 1) % enemies_and_players[enemySide].size();
			}
			// move down
			else if (isPressed->code == sf::Keyboard::Key::S) {
				pointer_fixer_2:
				target_pointer = (target_pointer + 1) % enemies_and_players[enemySide].size();
			}
			// player side
			else if (isPressed->code == sf::Keyboard::Key::A || isPressed->code == sf::Keyboard::Key::D) {
				target_pointer = 0;
				enemySide = !enemySide;
			}
			// confirm selection
			else if (isPressed->code == sf::Keyboard::Key::Enter) {
				menu_animate_status = MenuState::FINISHED;
			}
			// go back
			else if (isPressed->code == sf::Keyboard::Key::Backspace) {
				menu_animate_status = MenuState::CHOOSING;
				background.showUI();
			}
			if (enemies_and_players[enemySide].at(target_pointer)->getHP() <= 0) {
				if (isPressed->code == sf::Keyboard::Key::W)
					goto pointer_fixer_1;
				else
					goto pointer_fixer_2;

			}

		}
		
	}
	updateTargets();
	updateText();
}



void SelectMenu::draw(sf::RenderWindow& window) {

	if (menu_animate_status == MenuState::CHOOSING || background.rate != Rate::STILL) {
		background.draw(window);
		for (sf::Text viewable_option : options_text) {
			window.draw(viewable_option);
		}
	}

	else if (menu_animate_status == MenuState::SELECTING) {
		for (SpriteStats* target : targets) {
			sf::RectangleShape test_shape;
			test_shape.setPosition((target->sprite.getGlobalBounds().getCenter())); 
			test_shape.setSize({ 50,50 });
			window.draw(test_shape);
		}
	}
}

Ability SelectMenu::getCurrentAction()
{
	if (curr_action.has_value()) {
		return curr_action.value();
	}
}


std::vector<SpriteStats*> SelectMenu::getCurrentTargets() {
	return targets;
}
SpriteStats* SelectMenu::getMainTarget() {
	return enemies_and_players[enemySide].at(target_pointer);
}
