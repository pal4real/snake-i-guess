#pragma once

#include <deque>
#include <SFML/Graphics.hpp>
#include "constants.h"

enum class Direction { Up, Down, Left, Right };

struct Tile {
    int x, y;
    Tile(int x, int y) : x(x), y(y) {}
    Tile() : x(0), y(0) {}
};

class Snake {
    public:
        Snake();

        void reset();
        void set_queued_dir(Direction dir);
        bool move();        // returns false on self-collision
        void grow_next();   // flag growth on next move

        bool is_on(int x, int y) const;
        Tile head() const;

        void render(sf::RenderTarget& target, sf::RectangleShape& tile_shape) const;

    private:
        std::deque<Tile> body;
        Direction        dir;
        Direction        queued_dir;
        bool             should_grow;
};