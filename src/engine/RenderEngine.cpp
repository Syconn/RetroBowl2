//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"

#include "GameEngine.h"

#include <algorithm>

RenderEngine::RenderEngine(GameEngine& engine, sf::RenderWindow& window): background(engine.getResources().getAtlas().getTexture("field.png")), window(window), configuration(engine.getConfiguration()) {
    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({configuration.xView, Y_VIEW});
    window.setView(gameView);
}

void RenderEngine::updateCamera() {
    sf::Vector2f view = {configuration.xView, Y_VIEW};
    view.x = std::clamp(view.x, configuration.xViewMin, configuration.xViewMax);
    gameView.setCenter(view);
}

void RenderEngine::render() {
    if (gameView.getCenter().x != configuration.xView) updateCamera();
    window.setView(gameView);
    window.draw(background);
}

sf::Vector2f RenderEngine::mapPixelToWorld(const sf::Vector2i pixel) const {
    return window.mapPixelToCoords(pixel, gameView);
}