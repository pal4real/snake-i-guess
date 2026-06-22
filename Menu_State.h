#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

#include "State.h"
#include "constants.h"

class Menu_State: public State
{
    private:
        sf::Font font;
        std::optional<sf::Text> title;
        std::optional<sf::Text> prompt;
    
    public:
        Menu_State();

        void on_enter() override;
        void on_exit()  override;

        void handle_event(sf::Event const& event, Game& game) override;
        void update(float dt, Game& game) override;
        void render(sf::RenderTarget& target) override;
};