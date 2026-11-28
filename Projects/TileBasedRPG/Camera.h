#pragma once
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include <vector>


class Camera {
public:
	float number_lerp(float start, float end, float percentage_amount) {
		return start + percentage_amount * (end - start);
	}
	sf::Vector2f vector_lerp(sf::Vector2f start, sf::Vector2f end, float percentage_amount) {
		return start + percentage_amount * (end - start);
	}
	const float NUM_FRAMES_TO_REFOCUS = 7;
	float current_frame = 0;

	Camera() : camera_view({0,0} ,{640,360}) {};

	void set_area_to_focus(ENTC::Entity&);
	void update_camera_position(ENTC::Entity&);
	void set_window_view(sf::RenderWindow&);
	int getId();
	int getLayer();
	void zoom();
private:
	int current_id = 0;;
	int current_layer = 0;
	sf::View camera_view;
	
	sf::Vector2f before;
	sf::Vector2f target;
};
