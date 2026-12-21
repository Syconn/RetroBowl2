//
// Created by Aidan on 12/20/2026.
//

#include "../engine/GameEngine.h"

GameEngine::GameEngine():
    window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Retro Bowl 2", sf::Style::Close),
    renderer(window)
{
    window.setVerticalSyncEnabled(true);
}

void GameEngine::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        const auto deltaTime = clock.restart().asSeconds();

        processEvents();
        tick(deltaTime);
        render();
    }
}

void GameEngine::processEvents() {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) window.close();
    }
}

void GameEngine::tick(const float deltaTime) {
    // player.tick(deltaTime);
}

void GameEngine::render() const {
    renderer.render();
}
