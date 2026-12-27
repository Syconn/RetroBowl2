//
// Created by Aidan on 12/20/2026.
//

#include "GameEngine.h"
#include "imgui-SFML.h"

GameEngine::GameEngine(): window(sf::VideoMode(GetWindowSize()), "Retro Bowl 2"), renderer(*this, window), debugger(*this), gameManager(configuration), inputHandler(*this, window), resourceManager(preferences) {
    window.setVerticalSyncEnabled(true);

    const sf::Image icon("resources/assets/icon.png");
    window.setIcon(icon);
}

void GameEngine::run() {
    sf::Clock clock;

    if (!ImGui::SFML::Init(window)) return;

    while (window.isOpen()) {
        const auto deltaTime = clock.restart();

        ImGui::SFML::Update(window, deltaTime);
        processEvents();
        tick(deltaTime.asSeconds());
        render();
    }

    ImGui::SFML::Shutdown();
}

void GameEngine::processEvents() {
    while (const auto event = window.pollEvent()) {
        ImGui::SFML::ProcessEvent(window, *event);
        inputHandler.handleEvents(*event);
        if (event->is<sf::Event::Closed>()) window.close();
    }
}

void GameEngine::tick(const float deltaTime) {
    resourceManager.tick();
    gameManager.tick(deltaTime);
    debugger.tick(deltaTime);
}

void GameEngine::render() {
    window.clear(sf::Color::Black);

    renderer.render();
    debugger.renderDebugComponents(window);
    gameManager.render(window);

    window.resetGLStates();
    debugger.renderDebugMenu();
    ImGui::SFML::Render(window);

    window.display();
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