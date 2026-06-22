#pragma once

#include <SFML/Graphics.hpp>

#include "constants.h"

enum class StateID { Menu, Game };

class Game;

class State {
    public:
        virtual ~State() = default;

        virtual void on_enter() {}
        virtual void on_exit()  {}

        virtual void handle_event(sf::Event const& event, Game& game) = 0;
        virtual void update(float dt, Game& game) = 0;
        virtual void render(sf::RenderTarget& target) = 0;
};