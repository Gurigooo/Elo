#include "BattleScene.h"
std::vector<std::string> useable_flavour_text = {};
BattleScene::BattleScene(float ww, float wh) :
    camera({ 0.0,0.0 }, { (float)ww,(float)wh }){
}
BattleScene::~BattleScene() {}

void BattleScene::defineDrawList() {
    int enemyIndex = 0;
    int playerIndex = 0;

    for (auto unit : draw_list) {
        if (!unit->ally) {
            unit->setPosition(std::round(500 + (enemyIndex * 15)),std::round( 50 + (enemyIndex * 30)));
            enemyIndex++;
            continue;
        }
        unit->setPosition(std::round(150 - (playerIndex * 50)),std::round( 50 + (playerIndex * 60)));
        PlayerCard* pc = new PlayerCard(unit, { (float)(WINDOW_WIDTH * 0.02 + WINDOW_WIDTH * (playerIndex * 0.33)),(float)(WINDOW_HEIGHT * 0.75) });
        player_cards.push_back(pc);
        playerIndex++;
    }


    std::stable_sort(std::begin(draw_list), std::end(draw_list),
        [](const SpriteStats* l, const SpriteStats* r) {
            return l->sprite.getPosition().y < r->sprite.getPosition().y;
        });
}
std::vector<SpriteStats*> BattleScene::returnEnemies() {
    std::vector<SpriteStats*> enemies;
    for (auto unit : draw_list) {
        if (!unit->ally) enemies.push_back(unit);
    }

    return enemies;
}
std::vector<SpriteStats*> BattleScene::returnPlayers() {
    std::vector<SpriteStats*> players;
    for (auto unit : draw_list) {
        if (unit->ally) players.push_back(unit);
    }

    return players;
}

void BattleScene::clean() {
    BattleStates battle_states = DECIDENEXT;
    for (SpriteStats* entity : draw_list) delete entity;
    for (PlayerCard* card : player_cards) delete card;
    SpriteStats* current_unit = nullptr;
    action_bar.clear();
    draw_list.clear();
    player_cards.clear();
    
    player_select_menu.resetMenu();
    current_targets = {};
    current_ability = {};
}

//TESTING
void BattleScene::loadNewBattle() {


    draw_list.push_back(new SpriteStats(1, players["Leo"]));
    draw_list.push_back(new SpriteStats(1, players["Celeste"]));
    draw_list.push_back(new SpriteStats(1, players["Echo"]));

    int number_of_enemies = findRandomInt(1, 2);

    for (int i = 0; i < number_of_enemies; i++) {
        int random_enemy = findRandomInt(0, fighters.size() - 1);
        auto f = fighters.begin();
        std::advance(f, random_enemy);
        draw_list.push_back(new SpriteStats(0, f->second));
    }

    int count = 0;
    for (auto unit : draw_list) {
        unit->id = count++;
        action_bar.push_to_action_bar(unit);
    }

    this->defineDrawList();

    std::map<std::string, int> starting_battle_text = {};

    for (auto e : draw_list) {
        if (e->ally)continue;
        if (starting_battle_text.count(e->base->name)) {
            starting_battle_text.emplace(e->base->name, starting_battle_text.at(e->base->name)++);
        }
        else {
            starting_battle_text.emplace(e->base->name, 1);
        }
    }
    std::string starting_text = "";
    auto pair = starting_battle_text.begin();
    if (starting_battle_text.size() == 1) {
            if (pair->second > 1) {
                starting_text += std::to_string(pair->second) + " " + pair->first + "'s Approach You!";
            }
            else if (pair->second == 1) {
                if (isVowel(pair->first.front()))
                    starting_text += " an " + pair->first + " Approach You";
                else {
                    starting_text += " a " + pair->first + " Approach You";
                }
            }
    }
    else if (starting_battle_text.size() == 2) {
        if (pair->second > 1) {
            starting_text += std::to_string(pair->second) + " " + pair->first + "'s and ";
        }
        else if (pair->second == 1) {
            if (isVowel(pair->first.front()))
                starting_text += "an " + pair->first + " and ";
            else {
                starting_text += "a " + pair->first + " and ";
            }
        }
        pair++;
        if (pair->second > 1) {
            starting_text += std::to_string(pair->second) + " " + pair->first + "'s Approach You";
        }
        else if (pair->second == 1) {
            if(isVowel(pair->first.front()))
                starting_text += "an " + pair->first + " Approach You";
            else {
                starting_text += "a " + pair->first + " Approach You";
            }
        }
    }
    else {
        starting_text = "A Group Approaches You";
    }
    battle_box.load_conversation(false,starting_text);

    player_select_menu = SelectMenu(returnEnemies(), returnPlayers());
    this->action_bar.position = { battle_box.background.getPosition().x ,{battle_box.background.getPosition().y + battle_box.background.getSize().y}};
    this->action_bar.size = { battle_box.background.getSize().x,20 };
    std::cout << draw_list.size() << '\n';

    battle_states = DECIDENEXT;
    in_battle = true;
}

bool BattleScene::battleEndCheck(){
    return in_battle;
}
bool BattleScene::run(sf::RenderWindow& window) {
    if (!in_battle) return false;
    camera.setCenter({camera.getSize().x / 2, camera.getSize().y / 2});
    window.setView(camera);
                              //UPDATE//
    switch (battle_states) {
    case STARTTURN:
        if (current_unit->getHP() < 0) {
            battle_states = BattleStates::CHECKIFFINISHED;
            break;
        }
        for (auto c : draw_list) {
            if (c->getHP() > 0) {
                for (auto s : c->base->battle_flavour_text) {
                    useable_flavour_text.push_back(s);
                }
            }
        }
        if (useable_flavour_text.size() == 0) {
            battle_box.load_conversation(true, "Somehow no one has anything to say");
        }
        else {
            battle_box.load_conversation(true, useable_flavour_text[findRandomInt(1, useable_flavour_text.size()) - 1]);
        }
        current_unit->start_turn();
        battle_states = BattleStates::CHOOSE;
        break;

    case CHOOSE:
        // change when player is moving around menu(or ai is choosing attack)
        if (player_select_menu.isNone()) {
            if (!current_unit->ally) {
                getRandomAbility();
                getRandomTarget();

                battle_states = BattleStates::BEGINACTION;
            }
            else if (current_unit->ally) {
                player_select_menu.setupMenu(current_unit);
                player_select_menu.background.showUI();
            }
        }


        if (player_select_menu.isFinished()) {
            current_ability = player_select_menu.getCurrentAction();
            current_targets = player_select_menu.getCurrentTargets();

            if (battle_box.isFinished())
                battle_states = BattleStates::BEGINACTION;

        }
        break;
        //takes the unit turn
    case BEGINACTION:
        // when actually taking turn do this -;
        battle_time_rem = battle_time_wait;
        current_unit->isActing = true;
        current_unit->base->animation_manager.preemptAnimation(current_ability.abilityAni);
        battle_box.load_conversation(false, current_unit->base->name + " uses " + current_ability.abilityName + ".");
        battle_states = BattleStates::DOACTION;
        break;
    case DOACTION:
    {
        if (current_unit->isActing && current_unit->base->animation_manager.checkIfFinished()) {
            current_unit->base->animation_manager.preemptAnimation("Idle");
            current_unit->isActing = false;

            information_returned = current_ability.effect(current_unit, current_targets);
            std::reverse(information_returned.begin(), information_returned.end());
            current_unit->changeStaminaAbs((int)(current_ability.staminaCost));

        }
        else if (battle_box.isFinished() && !information_returned.empty() && !current_unit->isActing) {
            battle_box.add_to_current_conversation(*(information_returned.end() - 1));
            information_returned.pop_back();
        }
        else if(!current_unit->isActing){
            battle_time_rem -= 2;
            if (battle_time_rem < 0 && battle_box.isFinished()) {
                action_bar.push_to_action_bar(current_unit);
                battle_states = BattleStates::CHECKIFFINISHED;
            }
        }
        break;
        //checks if battle is over(could also be used to check if turn should end or not)
    }
    case CHECKIFFINISHED:
        if (action_bar.players_win()) {
            int xp = 0;
            for (auto& entity : draw_list) {
                 if (!entity->ally) 
                     xp += entity->base->xp;
            }
            battle_box.load_conversation(false, "You Won!");
            information_returned.push_back("You gained " + std::to_string(xp) + " xp points!");
            xp_holder.add_xp(xp);
            battle_states = BattleStates::LEAVE;
        }
        else if (action_bar.enemies_win()) {
            battle_box.load_conversation(false, "You Lost...");
            information_returned.push_back("Better luck next time");
            battle_states = BattleStates::LEAVE;
        }
        else battle_states = BattleStates::DECIDENEXT;
    
        break;
    case LEAVE:
    {
        if (battle_box.isFinished() && !information_returned.empty()) {
            battle_box.add_to_current_conversation(*(information_returned.end() - 1));
            information_returned.pop_back();
            break;
        }
        if (battle_box.isFinished() && xp_holder.check_if_levelled() ) {
            level_up_players();
            battle_box.load_conversation(false, "You've Levelled up!");
            information_returned.push_back("You've gone from Level " + 
                std::to_string(xp_holder.curr_level - 1) + " to Level " + 
                std::to_string(xp_holder.curr_level));
            break;
        }
        if (battle_box.isFinished()) {
            clean();
            in_battle = false;
            return true;
        }
        break;
    }
    case DECIDENEXT:
        if (battle_box.isFinished() && action_bar.check_if_can_pop()) {
            useable_flavour_text = {};
            current_unit = action_bar.pop_from_action_bar();
            battle_states = BattleStates::STARTTURN;
        }
        else {
            action_bar.move();
            action_bar.lerp_action_bar();
            action_bar.speed_up();
            action_bar.update_action_bar();
            break;
        }

        player_select_menu.resetMenu();
        current_targets = {};
        current_ability = {};

        break;
    } 

    battle_box.update();

    //action_bar.print();

    if (player_select_menu.isSelecting()) {
        curr_target.change_player_card_content(player_select_menu.getMainTarget(), {WINDOW_WIDTH * 0.35f ,WINDOW_HEIGHT * 0.05f});
        curr_target.update();
    }
    for (PlayerCard* pc : player_cards) {
        if(pc != nullptr)
        pc->update();
    }

    player_select_menu.update();

    for (SpriteStats* x : draw_list) {
        // IDLE is default value, not actual value
        x->base->animation_manager.doAnimation("CONTINUE", "Idle", x->getSprite());
    }

                            //DRAW//

    for (SpriteStats* x : draw_list) {
        if(x->getHP() > 0)
        window.draw(x->sprite);
    }
    player_select_menu.draw(window);

    
    if(current_unit != nullptr && current_unit->ally)
        window.draw(current_unit->sprite);

    for (PlayerCard* pc : player_cards) {
        pc->draw(window);
    }

    if (!player_select_menu.isSelecting()) {
        battle_box.draw(window);
        action_bar.draw_action_bar(window);
    }
    else if (player_select_menu.isSelecting()) {
        curr_target.draw(window);
    }

    return false;

}
void BattleScene::getRandomAbility() {
    std::vector<Ability> ability_that_can_be_used;
    for (auto ability : current_unit->base->moveset) {
        if (ability.second.staminaCost <= current_unit->getStamina()) {
            ability_that_can_be_used.push_back(ability.second);
        }
  
    }

    current_ability = ability_that_can_be_used[findRandomInt(1, (int)ability_that_can_be_used.size()) - 1];
    
}
void BattleScene::getRandomTarget() {
    std::vector<SpriteStats*> target_selector = {};


    if (current_ability.targetRequired == false) {
        target_selector = (action_bar.return_all());
        current_targets = target_selector;
        return;
    }
    else if (current_ability.targetEnemy != true) {
        target_selector = action_bar.return_enemies();
    }
    else if (current_ability.targetEnemy == true) {
        target_selector = action_bar.return_players();
    }
    
    if (current_ability.size == AOE) {
        current_targets = target_selector;
    }
    else if (current_ability.size == SINGLE) {
        current_targets.push_back(target_selector[findRandomInt(1, (int)target_selector.size()) - 1]);
    }


}