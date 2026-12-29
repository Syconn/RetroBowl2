//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"
#include "GameEngine.h"
#include <algorithm>

RenderEngine::RenderEngine(GameEngine& engine): engine(engine), window(sf::VideoMode(GetWindowSize()), "Retro Bowl 2"), background(engine.getResources().getAtlas().getTexture("field.png")) {
    window.setVerticalSyncEnabled(true);
    const sf::Image icon("resources/assets/icon.png");
    window.setIcon(icon);

    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({engine.getConfiguration().xView, Y_VIEW});
    window.setView(gameView);

    if (!gameTexture.resize(GetWindowSize())) throw std::runtime_error("Failed to create render texture");
}

void RenderEngine::updateCamera() {
    sf::Vector2f view = {engine.getConfiguration().xView, Y_VIEW};
    view.x = std::clamp(view.x, engine.getConfiguration().xViewMin, engine.getConfiguration().xViewMax);
    gameView.setCenter(view);
}

void RenderEngine::render() {
    if (gameView.getCenter().x != engine.getConfiguration().xView) updateCamera();

    gameTexture.clear(sf::Color::Black);
    gameTexture.setView(gameView);

    gameTexture.draw(background);
    engine.render(gameTexture);
    gameTexture.display();

    window.clear(sf::Color::Black);
    window.setView(window.getDefaultView());



    window.draw(sf::Sprite{gameTexture.getTexture()});
    window.display();
}

sf::Vector2f RenderEngine::mapPixelToWorld(const sf::Vector2i pixel) const {
    return window.mapPixelToCoords(pixel, gameView);
}

sf::RenderWindow &RenderEngine::getWindow() {
    return window;
}
