#include "Entity.h"
#include "ResourceCentre.h"
bool ENTC::y_sorting_algorithm(ENTC::Entity& a, ENTC::Entity& b) {
    float a_y = 0;
    float b_y = 0;
    if (ENTC::does_component_exist({ "CollisionComponent" }, a)) {
        CollisionComponent* collidea = dynamic_cast<CollisionComponent*>(a.components.at("CollisionComponent"));
        a_y = collidea->collision_box.position.y;
    }
    else if (ENTC::does_component_exist({ "SpriteComponent" }, a)) {
        SpriteComponent* spritea = dynamic_cast<SpriteComponent*>(a.components.at("SpriteComponent"));
        a_y = spritea->current_sprite.getPosition().y;
    }
    if (ENTC::does_component_exist({ "CollisionComponent" }, b)) {
        CollisionComponent* collideb = dynamic_cast<CollisionComponent*>(b.components.at("CollisionComponent"));
        b_y = collideb->collision_box.position.y;
    }
    else if (ENTC::does_component_exist({ "SpriteComponent" }, b)) {
        SpriteComponent* spriteb = dynamic_cast<SpriteComponent*>(b.components.at("SpriteComponent"));
        b_y = spriteb->current_sprite.getPosition().y;
    }
    return a_y < b_y;
}

void ENTC::y_sort(std::list<Entity>& list_of_entities) {
    if (std::is_sorted(list_of_entities.begin(), list_of_entities.end(),y_sorting_algorithm))return;
    list_of_entities.sort(y_sorting_algorithm);
}

void ENTC::update_player_components(std::list<Entity>& list_of_entities){
    for (ENTC::Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({"PlayerControlledComponent","VelocityComponent","SpriteComponent","AnimationComponent"},e)) continue;
        
        PlayerControlledComponent* pc = dynamic_cast<PlayerControlledComponent*>(e.components.at("PlayerControlledComponent"));
        if (!pc->on) return;
        if (pc->sleep_counter > 0) {
            pc->sleep_counter--;
            return;
        }
        SpriteComponent* sc = dynamic_cast<SpriteComponent*>(e.components.at("SpriteComponent"));
        VelocityComponent* pcc = dynamic_cast<VelocityComponent*>(e.components.at("VelocityComponent"));
        AnimationComponent* ac = dynamic_cast<AnimationComponent*>(e.components.at("AnimationComponent"));
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            pcc->velocity = { pcc->base_speed,0};
            ac->animation_manager.doAnimation("Right", &sc->current_sprite);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            pcc->velocity = { 0,-1 * pcc->base_speed };
            ac->animation_manager.doAnimation("Up", &sc->current_sprite);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            pcc->velocity = { -1 * pcc->base_speed ,0 };
            ac->animation_manager.doAnimation("Left", &sc->current_sprite);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            pcc->velocity = { 0,pcc->base_speed };
            ac->animation_manager.doAnimation("Down", &sc->current_sprite);
        }
        else {
            pcc->velocity = { 0,0 };
            ac->animation_manager.doAnimation("HOLD", "Down", &sc->current_sprite);
        }
    }
}

void ENTC::update_velocity_components(std::list<ENTC::Entity>& list_of_entities) {
    for (ENTC::Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({"VelocityComponent","SpriteComponent"}, e)) continue;

        ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(e.components.at("SpriteComponent"));
        ENTC::VelocityComponent* vc = dynamic_cast<ENTC::VelocityComponent*>(e.components.at("VelocityComponent"));
        sc->current_sprite.move(vc->velocity);
    }
}
 
void ENTC::update_collision_box_positions(std::list<ENTC::Entity>& list_of_entities) {
    for (ENTC::Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({"SpriteComponent","CollisionComponent" }, e)) continue;
    
        ENTC::CollisionComponent* sc = dynamic_cast<ENTC::CollisionComponent*>(e.components.at("CollisionComponent"));
        ENTC::SpriteComponent* sprite = dynamic_cast<ENTC::SpriteComponent*>(e.components.at("SpriteComponent"));
        sc->collision_box.position = {(sprite->current_sprite.getPosition().x + sc->x * sprite->current_sprite.getScale().x ),(sprite->current_sprite.getPosition().y + sc->y * sprite->current_sprite.getScale().y) };
        sc->collision_box.size = { sc->width * sprite->current_sprite.getScale().x,sc->height * sprite->current_sprite.getScale().y };
    }
}

void ENTC::check_collision_components(std::list<Entity>& list_of_entities){
    std::vector<Entity> colliders;
    colliders.reserve(list_of_entities.size());
    for (Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({"CollisionComponent"}, e)) continue;

        ENTC::CollisionComponent* sc = dynamic_cast<ENTC::CollisionComponent*>(e.components.at("CollisionComponent"));
        sc->entities_colliding_with.clear();
        colliders.push_back(e);
    }

    
    for (int entityi = 0; entityi < colliders.size(); entityi++) {
        ENTC::CollisionComponent* sc = dynamic_cast<ENTC::CollisionComponent*>(colliders[entityi].components.at("CollisionComponent"));
        for (int othere = 0; othere < colliders.size(); othere++) {
            ENTC::CollisionComponent* othersc = dynamic_cast<ENTC::CollisionComponent*>(colliders[othere].components.at("CollisionComponent"));
            if (sc == othersc) continue;
           
            if (sc->collision_box.findIntersection(othersc->collision_box)) {
                sc->entities_colliding_with.push_back(colliders[othere].id);
            }
        }
    }
}

void ENTC::print_collisions(std::list<ENTC::Entity>& list_of_entities,sf::RenderWindow& temp_window) {
    for (Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({ "CollisionComponent" }, e)) continue;
        ENTC::CollisionComponent* cc = dynamic_cast<ENTC::CollisionComponent*>(e.components.at("CollisionComponent"));

        sf::RectangleShape collide_mask;
        collide_mask.setSize({ (float)cc->collision_box.size.x ,(float)cc->collision_box.size.y });
        collide_mask.setPosition({cc->collision_box.position.x,cc->collision_box.position.y});
        temp_window.draw(collide_mask);        
        for (int x : cc->entities_colliding_with) {
            std::cout << std::to_string(e.id) << " IS COLLIDING WITH " << x << '\n';
        }
    }
}

ENTC::Entity& ENTC::find_entity_with_id(std::list<Entity>& list_of_entities, int id) {
    for (auto& entity : list_of_entities) {
        if (entity.id == id) return entity;
    }
}

void ENTC::enforce_static_collidables(std::list<Entity>& list_of_entities){
    for (ENTC::Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({ "CollisionComponent"}, e)) continue;
        ENTC::CollisionComponent* sc = dynamic_cast<ENTC::CollisionComponent*>(e.components.at("CollisionComponent"));
        
        if (!sc->isStatic) continue;
       
        for (int id : sc->entities_colliding_with) {
            ENTC::Entity& possible_velocity = find_entity_with_id(list_of_entities,id);
            if (!ENTC::does_component_exist({ "SpriteComponent","VelocityComponent"}, possible_velocity)) continue;
            ENTC::VelocityComponent* vc = dynamic_cast<ENTC::VelocityComponent*>(possible_velocity.components.at("VelocityComponent"));
            ENTC::SpriteComponent* sprite = dynamic_cast<ENTC::SpriteComponent*>(possible_velocity.components.at("SpriteComponent"));
            
            sprite->current_sprite.move(vc->velocity * -1.f);
            vc->velocity = { 0,0 };
                  
        }
    }
}

void ENTC::draw_entities(std::list<ENTC::Entity>& list_of_entities, sf::RenderWindow& temp_window) {
	
    for (ENTC::Entity& e : list_of_entities) {
        if (!ENTC::does_component_exist({"SpriteComponent"}, e)) continue;
		ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(e.components.at("SpriteComponent"));
        
        sc->current_sprite.setPosition({std::floor(sc->current_sprite.getPosition().x + 0.375f),
            std::floor(sc->current_sprite.getPosition().y + 0.375f)});
        temp_window.draw(sc->current_sprite);
	}
}
ENTC::PortalComponent* ENTC::room_switch(std::list<Entity>& list_of_entities){
    for (auto& e : list_of_entities) {
        if (!ENTC::does_component_exist({ "PortalComponent","CollisionComponent"}, e)) continue;
        
        ENTC::PortalComponent* pc = dynamic_cast<ENTC::PortalComponent*>(e.components.at("PortalComponent"));
        ENTC::CollisionComponent* sc = dynamic_cast<ENTC::CollisionComponent*>(e.components.at("CollisionComponent"));

        for (int id : sc->entities_colliding_with) {
            ENTC::Entity& entity = find_entity_with_id(list_of_entities, id);
            if (ENTC::does_component_exist({ "PlayerControlledComponent" }, entity)) return pc;
        }
    }
    return nullptr;
}

std::optional<ENTC::Entity> ENTC::find_entity_with_player_component(std::list<Entity>& entities){
    for (auto& e : entities) {
        if (e.components.find("PlayerControlledComponent") != e.components.end()) return e; 
    }
    return std::nullopt;
}


ENTC::SpriteComponent::SpriteComponent(const sf::Texture& t) : current_sprite(t){}


                                        // serialize section
void ENTC::PortalComponent::define_component(json& j) {
    dir_of_room = j.at("dir_of_room").get<std::string>();
    x_to_spawn = j.at("x_to_spawn").get<float>();
    y_to_spawn = j.at("y_to_spawn").get<float>();
}
void ENTC::AnimationComponent::define_component(json& j) {
    animation_manager = global_resource_manager.getAnimation(j.at("filepath").get<std::string>());
    animation_speed = j.at("speed").get<float>();

}
void ENTC::SpriteComponent::define_component(json& j){
		sf::Sprite sprite(global_resource_manager.getTexture(j.at("filepath").get<std::string>()));

		sprite.setTextureRect(sf::IntRect({ j.at("texture_start")[0].get<int>(),j.at("texture_start")[1].get<int>() },
			{ j.at("sprite_size")[0].get<int>(),j.at("sprite_size")[1].get<int>() }));

		sprite.setScale({ j.at("scale").get<float>(),j.at("scale").get<float>() });
		
		current_sprite = sprite;
}
void ENTC::VelocityComponent::define_component(json& j) {
    base_speed = j.at("basespeed").get<float>();    
}
void ENTC::CollisionComponent::define_component(json& j){
    collision_box = sf::FloatRect({ j.at("x").get<float>(),j.at("y").get<float>() }, { j.at("width").get<float>(),j.at("height").get<float>() });
    x = j.at("x").get<float>();
    y = j.at("y").get<float>();
    width = j.at("width").get<float>();
    height = j.at("height").get<float>();
}


                                       // ENTITY HELPER FUNCS

void ENTC::Entity::clean_entity(){
    if (components.find("PlayerControlledComponent") != components.end()) return;
	
    
    for (auto& comps : components) {
		delete comps.second;
	}
}

void ENTC::Entity::move_entity_to(int x, int y){
	if (components.find("SpriteComponent") == components.end()) return;

	ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(components.at("SpriteComponent"));
	sf::Vector2f scale = sc->current_sprite.getScale();
	sc->current_sprite.setPosition({x * scale.x,(float)y * scale.y});
}

void ENTC::Entity::scale_to(int width, int height){
    if (components.find("SpriteComponent") == components.end()) return;

    ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(components.at("SpriteComponent"));
    sf::Vector2f size = sc->current_sprite.getGlobalBounds().size;
    
    float scalex = std::ceil(width * sc->current_sprite.getScale().x / size.x);
    float scaley = std::ceil(height * sc->current_sprite.getScale().y / size.y);

    sc->current_sprite.scale({ scalex,scaley });
}

const sf::Vector2f ENTC::Entity::getPositionCentre() const{
    if (components.find("SpriteComponent") == components.end()) return {0.0f,0.0f};
	ENTC::SpriteComponent* sc = dynamic_cast<ENTC::SpriteComponent*>(components.at("SpriteComponent"));
    return {sc->current_sprite.getPosition().x + sc->current_sprite.getGlobalBounds().size.x / 2,sc->current_sprite.getPosition().y + sc->current_sprite.getGlobalBounds().size.y / 2};
    return {sc->current_sprite.getPosition().x + sc->current_sprite.getGlobalBounds().size.x / 2,sc->current_sprite.getPosition().y + sc->current_sprite.getGlobalBounds().size.y / 2};
}

bool ENTC::does_component_exist(std::vector<std::string> components, ENTC::Entity& e){
    for (std::string component : components) {
        if (e.components.find(component) == e.components.end()) return false;
    }
    return true;
}

