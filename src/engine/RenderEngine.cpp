//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"
#include <algorithm>

RenderEngine::RenderEngine(sf::RenderWindow& window, Settings& settings):
    window(window),
    settings(settings),
    backgroundTexture("resources/assets/field.png"),
    background(backgroundTexture)
{
    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({settings.view.xView, Y_VIEW});
    window.setView(gameView);

    // TODO Temp
    player.setPosition({settings.view.xView, Y_VIEW});
}

void RenderEngine::updateCamera() {
    sf::Vector2f view = {settings.view.xView, Y_VIEW};
    view.x = std::clamp(view.x, settings.view.xViewMin, settings.view.xViewMax);
    gameView.setCenter(view);
    window.setView(gameView);
}

void RenderEngine::render() {
    if (gameView.getCenter().x != settings.view.xView) updateCamera();

    window.draw(background);
    player.render(window);
}
