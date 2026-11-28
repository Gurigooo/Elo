#pragma
#include <SFML/Graphics.hpp>
#include "Overworld.h"
#include "ResourceCentre.h"
#include "Structs.h"
#include "GlobalEntities.h"

sf::ContextSettings setting;
sf::RenderWindow window;
void setSettings() {
    setting.antiAliasingLevel = 0;
}
void recreateWindow(){
    window.close();
    window.create(sf::VideoMode({ WINDOW_WIDTH,WINDOW_HEIGHT }), "Tile Based RPG", sf::State::Fullscreen, setting); 
    window.setVerticalSyncEnabled(true);
}

int main(){
    recreateWindow();
    global_resource_manager.init();
    init_fighters_temp();
    srand((unsigned)time(NULL));
    Overworld overworld((float)WINDOW_WIDTH, (float)WINDOW_HEIGHT);

    while (window.isOpen()){
        if (event_container.should_be_reset) {
            event_container.reset();
        }
        //event loop
        while (auto event = window.pollEvent()){
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::Resized>()) {
                sf::Vector2u resizeSize = sf::Vector2u{ window.getSize().x,window.getSize().x / 16 * 9 };
                window.setSize(resizeSize);
            }
            if (event->is<sf::Event::KeyReleased>()) {
                event_container.global_events = event.value();
            }
            else if (event->is<sf::Event::KeyPressed>()) {
                event_container.global_events = event.value();
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color::Black);
        overworld.run(window);
        window.display();

    }
}
