//
// Created by Aidan on 12/20/2026.
//

#include "GameEngine.h"
#include "imgui-SFML.h"

GameEngine::GameEngine(): window(sf::VideoMode(GetWindowSize()), "Retro Bowl 2"), renderer(window, settings), debugger(*this), gameManager(settings), inputHandler(*this, window) {
    window.setVerticalSyncEnabled(true);

    // TODO Move to Resource Manager
    const sf::Image icon("resources/assets/icon.png");
    window.setIcon(icon);

    // resourceManager.getData().getJson("sprites/football");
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

Settings &GameEngine::getSettings() {
    return settings;
}

RenderEngine &GameEngine::getRenderer() {
    return renderer;
}

ResourceManager &GameEngine::getResources() {
    return resourceManager;
}