#pragma once

#include <optional>
#include <SFML/Graphics.hpp>

#include "State.h"
#include "Snake.h"
#include "constants.h"

class Game_State : public State {
public:
    Game_State();

    void on_enter() override;
    void on_exit()  override;

    void handle_event(sf::Event const& event, Game& game) override;
    void update(float dt, Game& game) override;
    void render(sf::RenderTarget& target) override;

private:
    Snake              snake;
    Tile               food;
    float              timer;
    int                score;

    sf::Font           font;
    std::optional<sf::Text> score_text;
    sf::RectangleShape tile_shape;

    void reset();
    void place_food();
    void move(Game& game);
};