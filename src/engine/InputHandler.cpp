//
// Created by Aidan on 12/22/2026.
//

#include "InputHandler.h"
#include "GameEngine.h"

void InputHandler::handleEvents(const sf::Event &event) {
    if (const auto *mouseButtonPressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseButtonPressed->button == mouse_handler.snapOrThrow && !mouse_handler.throwButtonDown) {
            mouse_handler.throwButtonDown = true;
            mouse_handler.mouseStart = mouseButtonPressed->position;
            mouse_handler.mouseCurrent = mouseButtonPressed->position;
        }
        if (mouseButtonPressed->button == mouse_handler.toggleThrow && !mouse_handler.toggleThrowButtonDown) {
            mouse_handler.toggleThrowButtonDown = true;
            engine.getConfiguration().bulletPass = !engine.getConfiguration().bulletPass;
        }
    } else if (const auto *mouseButtonReleased = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mouseButtonReleased->button == mouse_handler.snapOrThrow) {
            if (mouse_handler.releaseCallback) {
                mouse_handler.releaseCallback(dragDistance() * engine.getPreferences().throwScalar);
                mouse_handler.releaseCallback = nullptr;
            }
            mouse_handler.throwButtonDown = false;
        }
        if (mouseButtonReleased->button == mouse_handler.toggleThrow) mouse_handler.toggleThrowButtonDown = false;
    } else if (const auto *mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        mouse_handler.mouseCurrent = mouseMoved->position;
    } else if (const auto* mouseWheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
        auto& config = engine.getConfiguration();

        config.yView -= mouseWheel->delta * 30.f;
        config.yView = std::clamp(config.yView, config.yViewMin, config.yViewMax);
    }
}

bool InputHandler::userJukedUp() {
    if (!engine.getRenderer().getWindow().hasFocus()) return false;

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
    if (!engine.getRenderer().getWindow().hasFocus()) return false;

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

void InputHandler::registerReleaseCallback(std::function<void(sf::Vector2f)> callback) {
    if (sf::Mouse::isButtonPressed(mouse_handler.snapOrThrow) && !mouse_handler.releaseCallback) mouse_handler.releaseCallback = std::move(callback);;
}

sf::Vector2f InputHandler::dragDistance() const {
    if (!mouse_handler.throwButtonDown) return {0.f, 0.f};

    const auto start = engine.getRenderer().mapPixelToWorld(mouse_handler.mouseStart);
    const auto current = engine.getRenderer().mapPixelToWorld(mouse_handler.mouseCurrent);
    return current - start;
}

KeyBindings &InputHandler::getBindings() {
    return bindings;
}