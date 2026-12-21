//
// Created by Aidan on 12/20/2026.
//

#include "GameEngine.h"
#include "imgui-SFML.h"

GameEngine::GameEngine():
    window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Retro Bowl 2", sf::Style::Close),
    renderer(window, settings),
    debugger(settings)
{
    window.setVerticalSyncEnabled(true);

    //TODO Move to Resource Manager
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

        if (event->is<sf::Event::Closed>()) window.close();
    }
}

void GameEngine::tick(const float deltaTime) {
    // player.tick(deltaTime);
}

void GameEngine::render() {
    window.clear(sf::Color::Black);

    renderer.render();

    window.resetGLStates();
    debugger.renderDebug();
    ImGui::SFML::Render(window);

    window.display();
}
