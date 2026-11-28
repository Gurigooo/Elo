#pragma once
#include <SFML/Graphics.hpp>


class StartMenu {
public:
	//called in main
	void update();
	void draw(sf::RenderWindow& window);
private:
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;


	void drawButtons();
	void checkButtons();
	
	//called when pressing respective buttons
	void moveSelection();
	bool startGame();
	void quitGame();
		

	//might be used later if i add user defined settings
	void showSettings();

};