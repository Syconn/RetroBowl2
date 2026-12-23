//
// Created by Aidan on 12/22/2026.
//

#include "InputHandler.h"

void InputHandler::handleEvents(const sf::Event& event) {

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

bool InputHandler::throwDown() const {
    return sf::Mouse::isButtonPressed(mouse_handler.snapOrThrow);
}

sf::Vector2i InputHandler::dragDistance() {
    // if ()
    return sf::Mouse::getPosition() - mouse_handler.mouseStart;
}

KeyBindings &InputHandler::getBindings() {
    return bindings;
}