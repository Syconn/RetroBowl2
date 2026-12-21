//
// Created by Aidan on 12/20/2026.
//

#pragma once

#include <SFML/Graphics.hpp>

#include "RenderEngine.h"
#include "../gameplay/Settings.h"
#include "debug/DebugUI.h"

inline constexpr unsigned int WINDOW_WIDTH = 1920 / 2;
inline constexpr unsigned int WINDOW_HEIGHT = 1080 / 2;

class GameEngine {
public:
    GameEngine();

    void run();

private:
    void processEvents();
    void tick(float deltaTime);
    void render();

    sf::RenderWindow window;
    Settings settings;
    RenderEngine renderer;
    DebugUI debugger;
};
