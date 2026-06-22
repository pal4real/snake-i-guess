#include "Game_State.h"
#include "Game.h"
#include <cstdlib>
#include <ctime>

Game_State::Game_State() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    font.openFromFile("assets/Ithaca-LVB75.ttf");
    score_text.emplace(font);
    score_text->setCharacterSize(20);
    score_text->setFillColor(sf::Color::White);
    score_text->setPosition({4.f, 4.f});

    tile_shape.setSize({Config::TILE - 1.f, Config::TILE - 1.f});

    reset();
}

void Game_State::on_enter() { reset(); }
void Game_State::on_exit()  {}

void Game_State::reset() {
    snake.reset();
    timer = 0.f;
    score = 0;
    place_food();
}

void Game_State::place_food() {
    do {
        food = { std::rand() % Config::COLS, std::rand() % Config::ROWS };
    } while (snake.is_on(food.x, food.y));
}

void Game_State::handle_event(sf::Event const& event, Game& game) {
    auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    switch (key->code) {
        case sf::Keyboard::Key::Up:    snake.set_queued_dir(Direction::Up);    break;
        case sf::Keyboard::Key::Down:  snake.set_queued_dir(Direction::Down);  break;
        case sf::Keyboard::Key::Left:  snake.set_queued_dir(Direction::Left);  break;
        case sf::Keyboard::Key::Right: snake.set_queued_dir(Direction::Right); break;
        default: break;
    }
}

void Game_State::move(Game& game) {
    if (!snake.move()) {
        game.change_state(StateID::Menu);
        return;
    }

    Tile head = snake.head();

    if (head.x < 0 || head.x >= Config::COLS ||
        head.y < 0 || head.y >= Config::ROWS) {
        game.change_state(StateID::Menu);
        return;
    }

    if (head.x == food.x && head.y == food.y) {
        score += 10;
        snake.grow_next();
        place_food();
    }
}


void Game_State::update(float dt, Game& game) {
    timer += dt;
    if (timer >= Config::STEP) {
        timer -= Config::STEP;
        move(game);
    }
}

void Game_State::render(sf::RenderTarget& target) {
    tile_shape.setFillColor(sf::Color::Red);
    tile_shape.setPosition({food.x * (float)Config::TILE, food.y * (float)Config::TILE});
    target.draw(tile_shape);

    snake.render(target, tile_shape);

    score_text->setString("Score: " + std::to_string(score));
    target.draw(*score_text);
}