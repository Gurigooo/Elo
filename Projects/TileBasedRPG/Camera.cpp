#include "Camera.h"


void Camera::set_area_to_focus(ENTC::Entity& e) {
    current_id = e.id;
    current_layer = e.curr_layer;
    before = camera_view.getCenter();
    current_frame = 0;
}
void Camera::update_camera_position(ENTC::Entity& e) {
    target = e.getPositionCentre();

    if(current_frame < NUM_FRAMES_TO_REFOCUS)
    current_frame++;


    float mult = current_frame / NUM_FRAMES_TO_REFOCUS;

    sf::Vector2f result = {number_lerp(before.x,target.x,mult),number_lerp(before.y,target.y,mult) };
    
    
    camera_view.setCenter({std::floor(result.x) + .375f,std::floor(result.y) + .375f});
}
void Camera::set_window_view(sf::RenderWindow& window) {
    window.setView(camera_view);
}



int Camera::getId() {
    return current_id;
}
int Camera::getLayer() {
    return current_layer;
}

void Camera::zoom(){
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageDown))
        camera_view.zoom(0.9f);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageUp)) {
        camera_view.zoom(1.1f);
    }

}
