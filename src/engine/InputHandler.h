//
// Created by Aidan on 12/22/2026.
//

#pragma once
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "SFML/Window/Mouse.hpp"

struct KeyBindings {
    sf::Keyboard::Scancode jukeUp = sf::Keyboard::Scancode::Up;
    sf::Keyboard::Scancode jukeDown = sf::Keyboard::Scancode::Down;
    sf::Mouse::Button snapOrThrow = sf::Mouse::Button::Left;

    bool jukeUpClicked = false;
    bool jukeDownClicked = false;
    bool snapOrThrowClicked = false;
};

class InputHandler {
public:
    explicit InputHandler(sf::RenderWindow& window): window(window) {};
    void handleEvents(const sf::Event& event);
    bool userJukeUp();
    bool userJukeDown();
    KeyBindings& getBindings();

private:
    sf::RenderWindow& window;
    KeyBindings bindings;
};
