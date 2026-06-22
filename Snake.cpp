#include "Snake.h"
#include "constants.h"

Snake::Snake() {
    reset();
}

void Snake::reset() {
    body.clear();
    body.push_back({ Config::COLS / 2,     Config::ROWS / 2 });
    body.push_back({ Config::COLS / 2 - 1, Config::ROWS / 2 });
    body.push_back({ Config::COLS / 2 - 2, Config::ROWS / 2 });

    dir         = Direction::Right;
    queued_dir  = Direction::Right;
    should_grow = false;
}

void Snake::set_queued_dir(Direction d) {
    if (d == Direction::Up    && dir == Direction::Down)  return;
    if (d == Direction::Down  && dir == Direction::Up)    return;
    if (d == Direction::Left  && dir == Direction::Right) return;
    if (d == Direction::Right && dir == Direction::Left)  return;
    queued_dir = d;
}

bool Snake::move() {
    dir = queued_dir;

    Tile next = body.front();
    switch (dir) {
        case Direction::Up:    next.y -= 1; break;
        case Direction::Down:  next.y += 1; break;
        case Direction::Left:  next.x -= 1; break;
        case Direction::Right: next.x += 1; break;
    }

    // exclude tail from collision check — it moves away
    for (int i = 0; i < (int)body.size() - 1; i++)
        if (body[i].x == next.x && body[i].y == next.y)
            return false;

    body.push_front(next);

    if (should_grow) {
        should_grow = false;
    } else {
        body.pop_back();
    }

    return true;
}

void Snake::grow_next() {
    should_grow = true;
}

bool Snake::is_on(int x, int y) const {
    for (auto const& t : body)
        if (t.x == x && t.y == y)
            return true;
    return false;
}

Tile Snake::head() const {
    return body.front();
}

void Snake::render(sf::RenderTarget& target, sf::RectangleShape& tile_shape) const {
    tile_shape.setFillColor(sf::Color::Green);
    for (auto const& t : body) {
        tile_shape.setPosition({t.x * (float)Config::TILE, t.y * (float)Config::TILE});
        target.draw(tile_shape);
    }
}