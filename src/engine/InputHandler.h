//
// Created by Aidan on 12/22/2026.
//

#pragma once
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "SFML/Window/Mouse.hpp"

#include <functional>

class GameEngine;
struct KeyBindings {
    sf::Keyboard::Scancode jukeUp = sf::Keyboard::Scancode::Up;
    sf::Keyboard::Scancode jukeDown = sf::Keyboard::Scancode::Down;

    bool jukeUpClicked = false;
    bool jukeDownClicked = false;
};

struct MouseHandler {
    sf::Mouse::Button snapOrThrow = sf::Mouse::Button::Left;
    sf::Mouse::Button toggleThrow = sf::Mouse::Button::Right; // TODO MAKE EITHER KEYBIND OR BUTTON

    sf::Vector2i mouseStart;
    sf::Vector2i mouseCurrent;
    bool throwButtonDown = false;
    bool toggleThrowButtonDown = false;
    std::function<void(sf::Vector2f)> releaseCallback;
};

class InputHandler {
public:
    explicit InputHandler(GameEngine& engine, sf::RenderWindow& window): engine(engine), window(window) {};
    void handleEvents(const sf::Event& event);
    bool userJukedUp();
    bool userJukedDown();
    void registerReleaseCallback(std::function<void(sf::Vector2f)> callback);
    KeyBindings& getBindings();
    [[nodiscard]] sf::Vector2f dragDistance() const;

private:
    GameEngine& engine;
    sf::RenderWindow& window;
    KeyBindings bindings;
    MouseHandler mouse_handler;
};
