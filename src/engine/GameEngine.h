//
// Created by Aidan on 12/20/2026.
//

#pragma once

#include <SFML/Graphics.hpp>

#include "RenderEngine.h"

inline constexpr unsigned int WINDOW_WIDTH = 1920;
inline constexpr unsigned int WINDOW_HEIGHT = 1080;

class GameEngine {
public:
    GameEngine();

    void run();

private:
    void processEvents();
    void tick(float deltaTime);
    void render() const;

    sf::RenderWindow window;
    RenderEngine renderer;
    // Player player;
};
