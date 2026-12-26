//
// Created by Aidan on 12/20/2026.
//

#pragma once

#include "InputHandler.h"

#include <SFML/Graphics.hpp>

#include "../gameplay/GameManager.h"
#include "../util/Settings.h"
#include "RenderEngine.h"
#include "debug/DebugManager.h"
#include "resource/ResourceManager.h"

inline sf::Vector2u GetWindowSize() {
    const auto desktop = sf::VideoMode::getDesktopMode().size;
    unsigned int width = 1920;
    unsigned int height = 1080;

    for (unsigned int divisor = 1; width > desktop.x || height > desktop.y; divisor++) {
        width = 1920 / divisor;
        height = 1080 / divisor;
    }

    return {width, height};
}

class GameEngine {
  public:
    GameEngine();
    void run();
    GameManager& getManager();
    InputHandler& getInputHandler();
    Settings& getSettings();
    RenderEngine& getRenderer();
    ResourceManager& getResources();

  private:
    void processEvents();
    void tick(float deltaTime);
    void render();

    ResourceManager resourceManager;
    sf::RenderWindow window;
    Settings settings;
    RenderEngine renderer;
    DebugManager debugger;
    GameManager gameManager;
    InputHandler inputHandler;
};
