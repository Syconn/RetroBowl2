//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../util/Background.h"

#include <SFML/Graphics.hpp>

inline constexpr float VIEW_WIDTH = 475.f, VIEW_HEIGHT = 230.f;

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

class GameEngine;

class RenderEngine {
  public:
    explicit RenderEngine(GameEngine&);
    void updateCamera();
    void render(float);
    void randomField();
    sf::Vector2f mapPixelToWorld(sf::Vector2i pixel) const;
    sf::RenderWindow& getWindow();

  private:
    GameEngine& engine;
    sf::RenderWindow window;
    sf::View gameView;
    Background background;
    sf::RenderTexture gameTexture;
};
