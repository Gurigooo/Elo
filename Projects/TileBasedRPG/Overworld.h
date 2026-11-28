#pragma once
#include <SFML/Graphics.hpp>
#include "Room.h"
#include "ResourceCentre.h"
#include "BattleScene.h"
#include "Structs.h"
class Overworld {
private:
    //init
public:
    // run overworld
    Overworld(float, float);
    void run(sf::RenderWindow&);

    Camera camera;
    Room current_room;
    BattleScene battleScene;
    void initRooms();
};
