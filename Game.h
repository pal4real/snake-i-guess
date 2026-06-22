#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <memory>

#include "State.h"
#include "constants.h"

class Game {
    private:
        sf::RenderWindow window;
        sf::Clock clock;
        
        sf::Music menu_music;
        //sf::Music game_music;

        std::map<StateID, std::unique_ptr<State>> states;
        StateID current_state;
        bool running;
        
        void handle_events();
        void update(float dt);
        void render();
    
    public:
        Game(std::string const & title);
        void run();
        void change_state(StateID id);

        sf::Music& get_menu_music() { return menu_music; }
        //sf::Music& get_game_music() { return game_music; }
};