//
// Created by Aidan on 12/20/2026.
//

#include "GameEngine.h"
#include "imgui-SFML.h"

void GameEngine::run() {
    sf::Clock clock;

    if (!ImGui::SFML::Init(renderer.getWindow())) return;

    while (renderer.getWindow().isOpen()) {
        const auto deltaTime = clock.restart();

        ImGui::SFML::Update(renderer.getWindow(), deltaTime);
        processEvents();
        tick(deltaTime.asSeconds());
        renderer.render();
    }

    ImGui::SFML::Shutdown();
}

void GameEngine::processEvents() {
    while (const auto event = renderer.getWindow().pollEvent()) {
        ImGui::SFML::ProcessEvent(renderer.getWindow(), *event);
        inputHandler.handleEvents(*event);
        if (event->is<sf::Event::Closed>()) renderer.getWindow().close();
    }
}

void GameEngine::tick(const float deltaTime) {
    resourceManager.tick();
    gameManager.tick(deltaTime);
    debugger.tick(deltaTime);
}

void GameEngine::render(sf::RenderTarget& target) {
    debugger.renderDebugComponents(target);
    gameManager.renderWindow(renderer.getWindow());

    target.resetGLStates();
    debugger.renderDebugMenu();
    ImGui::SFML::Render(target);
}

GameManager &GameEngine::getManager() {
    return gameManager;
}

InputHandler &GameEngine::getInputHandler() {
    return inputHandler;
}

Preferences &GameEngine::getPreferences() {
    return preferences;
}

Debug &GameEngine::getDebug() {
    return debug;
}

Configuration &GameEngine::getConfiguration() {
    return configuration;
}

RenderEngine &GameEngine::getRenderer() {
    return renderer;
}

ResourceManager &GameEngine::getResources() {
    return resourceManager;
}