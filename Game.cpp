#include "Game.h"
#include "Menu_State.h"
#include "Game_State.h"
#include "constants.h"

Game::Game(std::string const& title)
    : window(sf::VideoMode({(unsigned)Config::SCREEN_WIDTH, (unsigned)Config::SCREEN_HEIGHT}), title),
      current_state(StateID::Menu),
      running(false)
{
    window.setFramerateLimit(Config::FPS);

    if (menu_music.openFromFile("assets/in the vast expanse demo.ogg")) {
        menu_music.setLooping(true);
        menu_music.setVolume(80.f);
        menu_music.play();
    }

    /*if (game_music.openFromFile("assets/game.ogg")) {
        game_music.setLooping(true);
        game_music.setVolume(50.f);
    }*/

    states[StateID::Menu] = std::make_unique<Menu_State>();
    states[StateID::Game] = std::make_unique<Game_State>();

    states[current_state]->on_enter();
}

void Game::run() {
    running = true;
    clock.restart();

    while (running && window.isOpen()) {
        float dt = clock.restart().asSeconds();

        handle_events();
        update(dt);
        render();
    }
}

void Game::change_state(StateID id) {
    if (states.find(id) == states.end())
        return;

    states[current_state]->on_exit();
    current_state = id;
    states[current_state]->on_enter();
}

void Game::handle_events() {
    while (auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            running = false;
            window.close();
            return;
        }
        states[current_state]->handle_event(*event, *this);
    }
}

void Game::update(float dt) {
    states[current_state]->update(dt, *this);
}

void Game::render() {
    window.clear(sf::Color::Black);
    states[current_state]->render(window);
    window.display();
}