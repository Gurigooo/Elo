#include "UIBox.h"



UIBox::UIBox() {
	hide = false;

	this->corners.push_back(sf::IntRect({0,0}, {2,2}));
	this->corners.push_back(sf::IntRect({6,0}, {2,2}));
	this->corners.push_back(sf::IntRect({0,6}, {2,2}));
	this->corners.push_back(sf::IntRect({6,6}, {2,2}));

	this->x_sides.push_back(sf::IntRect({2,0}, {4,2}));
	this->x_sides.push_back(sf::IntRect({2,6}, { 4,2 }));

	this->y_sides.push_back(sf::IntRect({ 0,2 } ,{2,4}));
	this->y_sides.push_back(sf::IntRect({6,2}, {2,4}));

	this->center = sf::IntRect({2,2} ,{4,4});

	this->updateUIBox({ 0,0 }, { 0,0 });
}

std::vector<sf::Sprite> UIBox::getBox() const
{
	return box;
}
// least efficient 9 slice algo
void UIBox::updateUIBox(sf::Vector2f size,sf::Vector2f position)
{
	box.clear();
	currSize = size;
	float scaleX = (float)(size.x / global_resource_manager.getTile(name_of_item_being_used).size);
	float scaleY = (float)(size.y / global_resource_manager.getTile(name_of_item_being_used).size);
	sf::IntRect last_corner = corners.back();

	float xPos = ((last_corner.position.x + last_corner.size.x) * scaleX) - last_corner.size.x;
	float yPos = ((last_corner.position.y + last_corner.size.y) * scaleY) - last_corner.size.y;

	float scaleForGapsX = (xPos - last_corner.size.x) / (last_corner.position.x - last_corner.size.x);

	float scaleForGapsY = (yPos - last_corner.size.y) / (last_corner.position.y - last_corner.size.y);
	
	for (sf::IntRect corner : corners) {
		sf::Sprite sprite_corner = global_resource_manager.getItem(name_of_item_being_used,corner.position,corner.size);

		int multx = 0; int multy = 0;
		if (corner.position.x > 0) multx = 1;
		if (corner.position.y > 0) multy = 1;

		sprite_corner.setPosition({position.x + (xPos * multx),position.y + (yPos * multy)});
		box.push_back(sprite_corner);
	}
	for (sf::IntRect x_side : x_sides) {
		sf::Sprite sprite_x = global_resource_manager.getItem(name_of_item_being_used, x_side.position, x_side.size);

		int multx = 0; int multy = 0;

		if (x_side.position.y > 0) multy = 1;

		sprite_x.setPosition({position.x + (float)last_corner.size.x,position.y + (yPos * multy) });
		
		sprite_x.setScale({ scaleForGapsX,1 });
		box.push_back(sprite_x);
		
	}
	for (sf::IntRect y_side : y_sides) {
		sf::Sprite sprite_y = global_resource_manager.getItem(name_of_item_being_used, y_side.position, y_side.size);

		int multx = 0; int multy = 0;

		if (y_side.position.x > 0) multx = 1;

		sprite_y.setPosition({position.x + (xPos * multx) ,position.y + (float)last_corner.size.y});

		sprite_y.setScale({ 1,scaleForGapsY });

		box.push_back(sprite_y);

	}

	sf::Sprite center_sprite = global_resource_manager.getItem(name_of_item_being_used, center.position, center.size);

	center_sprite.setPosition({position.x + (float)center.position.x,position.y + (float)center.position.y});
	center_sprite.setScale({ scaleForGapsX, scaleForGapsY});
	box.push_back(center_sprite);
}


void UIBox::move(sf::Vector2f posMove)
{
	setPosition(getPosition() + posMove);
}
void UIBox::setPosition(sf::Vector2f posVec)
{
	updateUIBox(currSize,posVec);
	position_holder = getPosition().y;
}
sf::Vector2f UIBox::getPosition()
{
	return box.front().getGlobalBounds().position;
}
void UIBox::setSize(sf::Vector2f newSize){
	currSize = newSize;
	updateUIBox(currSize, getPosition());
}
sf::Vector2f UIBox::getSize() {
	return currSize;
}
void UIBox::draw(sf::RenderWindow& window) {
	for (sf::Sprite portionOfMenu : box) {
		window.draw(portionOfMenu);
	}
}
void UIBox::showUI()
{
	rate = Rate::OPEN;
	hide = false;
}
void UIBox::hideUI()
{
	rate = Rate::CLOSE;
	hide = true;
}
bool UIBox::animate(float h){
	if (rate != STILL) {
		if (rate == OPEN) {
			animation_counter += (h - animation_counter) / rate;
		}
		else if (rate == CLOSE) {
			animation_counter += (animation_counter) / rate;
		}
		float middle_of_select = position_holder + h / 2;

		updateUIBox({ currSize.x,animation_counter },
			{ getPosition().x, middle_of_select - animation_counter / 2 });

		if (animation_counter >= h || animation_counter <= h * .1) {
			if (rate == CLOSE) {
			}
			else if (rate == OPEN) {
			}
			rate = STILL;
		}

		return true;
	}

	return false;
}
