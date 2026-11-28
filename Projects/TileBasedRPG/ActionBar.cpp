#include "ActionBar.h"



std::vector<SpriteStats*> ActionBar::return_all()
{
	std::vector<SpriteStats*> x;
	for (auto& sprite : action_bar) {
		x.push_back(sprite.first);
	}
	return x;
}
std::vector<SpriteStats*> ActionBar::return_enemies()
{
	std::vector<SpriteStats*> x;
	for (auto& sprite : action_bar) {
		if(!sprite.first->ally)
		x.push_back(sprite.first);
	}
	return x;
}
std::vector<SpriteStats*> ActionBar::return_players()
{
	std::vector<SpriteStats*> x;
	for (auto& sprite : action_bar) {
		if (sprite.first->ally)
			x.push_back(sprite.first);
	}
	return x;
}
void ActionBar::clear() {
	action_bar.clear();
}
bool ActionBar::players_win() {
	for (auto& unit : action_bar) {
		if (!unit.first->ally && unit.first->getHP() > 0) return false;

	}
	return true;
}
bool ActionBar::enemies_win() {
	for (auto& unit : action_bar) {
		if (unit.first->ally && unit.first->getHP() > 0) return false;
	}
	return true;
}
void ActionBar::push_to_action_bar(SpriteStats* unit) {
	bool isDead = unit->getHP() <= 0;
	unit->action_point = LENGTH_OF_TURN + isDead;
	if (if_exists(unit)) {
		update_action_bar();
		if (isDead) action_bar.pop_back();
	}
	else {
		if (isDead) return;
		action_bar.push_back({ unit,{LENGTH_OF_TURN,0.0f} });
		update_action_bar();
	}	
}

bool ActionBar::if_exists(SpriteStats* unit) {
	for (auto u : action_bar) {
		if (u.first->id == unit->id) {
			return true;
		};
	};
	return false;
}
bool ActionBar::check_if_can_pop(){ 
	auto turn_taker = action_bar.begin();

	std::pair<SpriteStats*, std::pair<int, float>> it = *turn_taker;
	if (it.first->getHP() <= 0) { push_to_action_bar(it.first); return false; }
	if (it.second.first <= 0) return true;

	return false;

}
SpriteStats* ActionBar::pop_from_action_bar() {
	auto turn_taker = action_bar.begin();
	std::pair<SpriteStats*,std::pair<int,float>> it = *turn_taker;
	SpriteStats* curr_unit = it.first;
	return curr_unit;
}

void ActionBar::print() {
	std::cout << "PRINT START \n";
	for (auto unit : action_bar) {
		std::cout << unit.first->getHP() << "    " << unit.first->base->name << "  ACTIONPOINTSCURRENT " << unit.first->action_point << "  ACTIONPOINTSLERP " << unit.second.first << " ACTIONPOINTSLERPAMOUNT " << unit.second.second << '\n';
	}
	std::cout << "PRINT END\n";
	
}
void ActionBar::speed_up() {
	SPEED = 1;
	if (check_if_can_pop())return;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
		SPEED = 5;	
	}
}



void ActionBar::move() {
	if (check_if_can_pop()) {
		return;
	};



	for (auto& unit : action_bar) {
		unit.first->action_point -= SPEED * action_point_equation(unit.first);
	}
}

void ActionBar::update_action_bar() {
	std::sort(action_bar.begin(), action_bar.end(), [](const auto &a, const auto &b) {
			return a.first->action_point < b.first->action_point;
		});
}

int ActionBar::action_point_equation(SpriteStats* unit) {
	return unit->getStamina();
}

// for drawing
void ActionBar::lerp_action_bar() {
	for (auto& unit : action_bar) {
		if (unit.first->action_point == unit.second.first) {
			unit.second.second = 0;
		}else{
			int distance = unit.first->action_point - unit.second.first;
			float lerp_factor = distance / LERP_TIME;
			unit.second.second = lerp_factor;
			unit.second.first += unit.second.second;
		}
		
	}
}
void ActionBar::draw_action_bar(sf::RenderWindow& window) {
	float length_per_one_action_point = size.x / LENGTH_OF_TURN;

	for (auto& unit : action_bar) {
		if (unit.first->getHP() <= 0)continue;
		
		int distance_from_root = length_per_one_action_point * unit.second.first;
		sf::RectangleShape test;

		test.setSize({ 10,10 });
		test.setPosition({ this->position.x + distance_from_root,this->position.y + this->size.y / 2 });
		
		window.draw(test);

	}


}
