#include "Menu_State.h"
#include "constants.h"
#include "Game.h"

Menu_State::Menu_State() {
    font.openFromFile("assets/Ithaca-LVB75.ttf");

    title.emplace(font);
    title->setString("SERPENT");
    title->setCharacterSize(64);
    title->setFillColor(sf::Color::Green);
    title->setPosition({20.f, 20.f});

    prompt.emplace(font);
    prompt->setString("Press ENTER to play");
    prompt->setCharacterSize(28);
    prompt->setFillColor(sf::Color::White);
    prompt->setPosition({20.f, 100.f});
}

void Menu_State::on_enter() {}
void Menu_State::on_exit()  {}

void Menu_State::handle_event(sf::Event const& event, Game& game) {
    auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    if (key->code == sf::Keyboard::Key::Enter)
        game.change_state(StateID::Game);
}

void Menu_State::update(float dt, Game& game) {}

void Menu_State::render(sf::RenderTarget& target) {
    target.draw(*title);
    target.draw(*prompt);
}