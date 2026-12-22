//
// Created by Aidan on 12/20/2026.
//

#pragma once

#include <SFML/Graphics.hpp>

#include "../gameplay/GameManager.h"
#include "../gameplay/Settings.h"
#include "RenderEngine.h"
#include "debug/DebugManager.h"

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

  private:
    void processEvents();
    void tick(float deltaTime) const;
    void render();

    sf::RenderWindow window;
    Settings settings;
    RenderEngine renderer;
    DebugManager debugger;
    GameManager gameManager;
};
