//
// Created by Aidan on 12/20/2026.
//

#include "RenderEngine.h"
#include "GameEngine.h"
#include "imgui-SFML.h"

#include <algorithm>

RenderEngine::RenderEngine(GameEngine& engine) : engine(engine), window(sf::VideoMode(GetWindowSize()), "Retro Bowl 2"), background(engine.getResources()) {
    window.setVerticalSyncEnabled(true);
    window.setIcon(sf::Image{"resources/assets/icon.png"});

    gameView.setSize({VIEW_WIDTH, VIEW_HEIGHT});
    gameView.setCenter({engine.getConfiguration().xView, engine.getConfiguration().yView});
    window.setView(gameView);

    background.randomField();

    if (!gameTexture.resize(GetWindowSize())) throw std::runtime_error("Failed to create render texture");
}

void RenderEngine::updateCamera() {
    sf::Vector2f view = {engine.getConfiguration().xView, engine.getConfiguration().yView};
    view.x = std::clamp(view.x, engine.getConfiguration().xViewMin, engine.getConfiguration().xViewMax);
    gameView.setCenter(view);
}

void RenderEngine::render(const float elapsedTime) {
    if (gameView.getCenter().x != engine.getConfiguration().xView || gameView.getCenter().y != engine.getConfiguration().yView) updateCamera();
    window.clear(sf::Color::Black);
    window.setView(window.getDefaultView());

    gameTexture.clear(sf::Color::Transparent);
    gameTexture.setView(gameView);

    background.render(gameTexture);
    engine.render(gameTexture);
    engine.getManager().render(gameTexture);
    gameTexture.display();

    if (engine.getPreferences().crtEffect) window.draw(sf::Sprite{gameTexture.getTexture()}, engine.getResources().getShaders().crtShader({VIEW_WIDTH, VIEW_HEIGHT}, elapsedTime, engine.getPreferences().crtStrength));
    else window.draw(sf::Sprite{gameTexture.getTexture()});

    ImGui::SFML::Render(window);
    window.display();
}

void RenderEngine::randomField() {
    background.randomField();
}

sf::Vector2f RenderEngine::mapPixelToWorld(const sf::Vector2i pixel) const {
    return window.mapPixelToCoords(pixel, gameView);
}

sf::RenderWindow &RenderEngine::getWindow() {
    return window;
}
