//
// Created by Aidan on 12/22/2026.
//

#include "InputHandler.h"

void InputHandler::handleEvents(const sf::Event& event) {

}

bool InputHandler::userJukeUp() {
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

bool InputHandler::userJukeDown() {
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

KeyBindings &InputHandler::getBindings() {
    return bindings;
}