//
// Created by Aidan on 12/22/2026.
//

#pragma once
#include "SFML/Window/Keyboard.hpp"
#include "SFML/Window/Mouse.hpp"

struct KeyBindings {
    sf::Keyboard::Scancode jukeUp = sf::Keyboard::Scancode::Left;
    sf::Keyboard::Scancode jukeDown = sf::Keyboard::Scancode::Down;
    sf::Mouse::Button snapOrThrow = sf::Mouse::Button::Left;
};

class InputHandler {
public:
    KeyBindings& getBindings();

private:
    KeyBindings bindings;
};
