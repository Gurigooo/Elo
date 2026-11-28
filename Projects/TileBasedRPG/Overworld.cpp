#include "Overworld.h"
#include "Entity.h"


Overworld::Overworld(float ww,float wh) : battleScene(ww,wh){
    initRooms();
    std::optional<ENTC::Entity> player_entity;
    for (auto& layer : current_room.array_of_layers) {
        player_entity = ENTC::find_entity_with_player_component(layer);
        if (player_entity.has_value())break;
    }
    if(player_entity.has_value())
    camera.set_area_to_focus(player_entity.value());

}
void Overworld::initRooms() {
    current_room = Room("assets/Rooms/Room1.json");
    ENTC::Entity player = global_resource_manager.request_entity("Leo");
    player.move_entity_to(300, 300);
    player.curr_layer = 2;
    player.id = 9999;
    current_room.array_of_layers[player.curr_layer].push_back(player);
}



//RUNS OVERWORLD WILL PROBABLY SPLIT UP INTO SEPERATE FUNCTIONS
void Overworld::run(sf::RenderWindow& window) {
    static int battle_counter;
    if (battle_counter >= 300) {
        if (!battleScene.battleEndCheck()){
            battleScene.loadNewBattle();
        }
        else if (battleScene.battleEndCheck())
            if (battleScene.run(window)) {
                battle_counter = 0;
            }
       
        return;
    }
    else if(current_room.can_start_battle && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
        battle_counter = 300;
    }


    // update
     
    std::list<ENTC::Entity> linear_entity_list;
    for (auto& x : current_room.array_of_layers) {
        linear_entity_list.insert(linear_entity_list.end(),x.begin(),x.end());
    }
   
        ENTC::update_player_components(linear_entity_list);
        ENTC::update_velocity_components(linear_entity_list);

        ENTC::update_collision_box_positions(linear_entity_list);
        ENTC::check_collision_components(linear_entity_list);
        ENTC::enforce_static_collidables(linear_entity_list);
        //
        ENTC::PortalComponent* pc = ENTC::room_switch(linear_entity_list);
        if (pc != nullptr) {
            std::string file_dir = pc->dir_of_room;
            ENTC::Entity player = ENTC::find_entity_with_id(linear_entity_list,find_entity_with_player_component(linear_entity_list).value().id);

            ENTC::PlayerControlledComponent* pcc = dynamic_cast<ENTC::PlayerControlledComponent*>(player.components.at("PlayerControlledComponent"));
            pcc->sleep_counter = 8;
            ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(player.components.at("SpriteComponent"));
            ENTC::AnimationComponent* ac = dynamic_cast<ENTC::AnimationComponent*>(player.components.at("AnimationComponent"));
            ac->animation_manager.doAnimation("Down", &sc->current_sprite);
            
            player.move_entity_to(pc->x_to_spawn, pc->y_to_spawn);
            current_room = Room(file_dir);
            current_room.array_of_layers[current_room.playerlayer].push_back(player);
        }
        for (auto& entity_layer : current_room.array_of_layers) {

        ENTC::y_sort(entity_layer);
    }
    //camera
    for (auto& layer : current_room.array_of_layers) {
        for (auto& entity : layer) {
            if (entity.id == camera.getId()) {
                camera.update_camera_position(entity);
                break;
            }
        }
    }
    camera.zoom();
    camera.set_window_view(window);
    // draw
    for (auto entity_layer : current_room.array_of_layers) {
        ENTC::draw_entities(entity_layer, window);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
        ENTC::print_collisions(entity_layer, window);
    }


   
}