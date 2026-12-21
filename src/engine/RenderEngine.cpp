//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"
#include <algorithm>

RenderEngine::RenderEngine(sf::RenderWindow& window):
    window(window),
    backgroundTexture("resources/assets/field.png"),
    background(backgroundTexture)
{
    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({650.f, 150.f});
    window.setView(gameView);
}

void RenderEngine::moveCamera(float amount) {
    auto center = gameView.getCenter();

    center.x += amount;
    center.x = std::clamp(center.x, 237.5f, 1062.5f);

    gameView.setCenter(center);
    window.setView(gameView);
}

void RenderEngine::render() const {
    window.clear(sf::Color::Black);

    window.draw(background);
    player.render(window);

    window.display();
}
