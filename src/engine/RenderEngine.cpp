//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"

#include "GameEngine.h"

#include <algorithm>

//TODO TEMP BACKGROUND LOADER
RenderEngine::RenderEngine(GameEngine& engine, sf::RenderWindow& window): background(engine.getResources().getAtlas().getTexture("field.png")), window(window), settings(engine.getSettings()) {
    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({settings.view.xView, Y_VIEW});
    window.setView(gameView);
}

void RenderEngine::updateCamera() {
    sf::Vector2f view = {settings.view.xView, Y_VIEW};
    view.x = std::clamp(view.x, settings.view.xViewMin, settings.view.xViewMax);
    gameView.setCenter(view);
}

void RenderEngine::render() {
    if (gameView.getCenter().x != settings.view.xView) updateCamera();
    window.setView(gameView);
    window.draw(background);
}

sf::Vector2f RenderEngine::mapPixelToWorld(const sf::Vector2i pixel) const {
    return window.mapPixelToCoords(pixel, gameView);
}