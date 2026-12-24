//
// Created by Aidan on 12/22/2026.
//

#include "InputHandler.h"

void InputHandler::handleEvents(const sf::Event& event) {
    if (const auto* mouseButtonPressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (!mouse_handler.mouseDown && mouseButtonPressed->button == mouse_handler.snapOrThrow) {
            mouse_handler.mouseDown = true;
            mouse_handler.mouseStart = sf::Mouse::getPosition();
        }
    } else if (const auto* mouseButtonReleased = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mouseButtonReleased->button == mouse_handler.snapOrThrow) mouse_handler.mouseDown = false;
    }
}

bool InputHandler::userJukedUp() {
    if (!window.hasFocus()) return false;

    if (bindings.jukeUpClicked) {
        if (!sf::Keyboard::isKeyPressed(bindings.jukeUp)) bindings.jukeUpClicked = false;
        return false;
    }

    if (sf::Keyboard::isKeyPressed(bindings.jukeUp)) {
        bindings.jukeUpClicked = true;
        return true;
    }
    return false;
}

bool InputHandler::userJukedDown() {
    if (!window.hasFocus()) return false;

    if (bindings.jukeDownClicked) {
        if (!sf::Keyboard::isKeyPressed(bindings.jukeDown)) bindings.jukeDownClicked = false;
        return false;
    }

    if (sf::Keyboard::isKeyPressed(bindings.jukeDown)) {
        bindings.jukeDownClicked = true;
        return true;
    }
    return false;
}

sf::Vector2i InputHandler::dragDistance() {
    if (!mouse_handler.mouseDown) return {0, 0};
    return mouse_handler.mouseStart - sf::Mouse::getPosition();
}

KeyBindings &InputHandler::getBindings() {
    return bindings;
}