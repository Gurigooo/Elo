#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include "Structs.h"
#include "SpriteStats.h"
#include "GlobalEntities.h"
#include "PlayerCard.h"
#include "SelectMenu.h"
#include "DialogueBox.h"
#include "ActionBar.h"
// MOST LIKELY ONLY FOR TESTING DELETE WHEN FINISHED

enum BattleStates {
    STARTTURN,
    CHOOSE,
    BEGINACTION,
    DOACTION,
    CHECKIFFINISHED,
    LEAVE,
    DECIDENEXT
};


class BattleScene {
private:
    void clean();
    BattleStates battle_states = DECIDENEXT;
    
    int battle_time_wait = 30;
    int battle_time_rem = 0;


    SpriteStats* current_unit = nullptr;
    std::vector<SpriteStats*> current_targets = {};
    Ability current_ability;

    ActionBar action_bar;
    std::vector<SpriteStats*> draw_list = {};
    void defineDrawList();

    std::vector<PlayerCard*> player_cards = {};
    PlayerCard curr_target;
    SelectMenu player_select_menu;

    bool in_battle = false;
    
    sf::View camera;
    DialogueBox battle_box;
    std::vector<std::string> information_returned = {};

    void getRandomAbility();
    void getRandomTarget();

    std::vector<SpriteStats*> returnPlayers();
    std::vector<SpriteStats*> returnEnemies();

public:
    BattleScene(float, float);
    ~BattleScene();

    void loadNewBattle();
    bool battleEndCheck();
    bool run(sf::RenderWindow&);
};
