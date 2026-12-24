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

    bool jukeUpClicked = false;
    bool jukeDownClicked = false;
};

struct MouseHandler {
    sf::Mouse::Button snapOrThrow = sf::Mouse::Button::Left;
    sf::Vector2i mouseStart;
    bool mouseDown = false;
};

class InputHandler {
public:
    explicit InputHandler(sf::RenderWindow& window): window(window) {};
    void handleEvents(const sf::Event& event);
    bool userJukedUp();
    bool userJukedDown();
    bool throwDown() const;
    KeyBindings& getBindings();
    sf::Vector2i dragDistance();

private:
    sf::RenderWindow& window;
    KeyBindings bindings;
    MouseHandler mouse_handler;
};
