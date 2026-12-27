//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../util/Configuration.h"
#include <SFML/Graphics.hpp>

inline constexpr float VIEW_WIDTH = 475.f, VIEW_HEIGHT = 230.f, Y_VIEW = 150.f;

class GameEngine;

class RenderEngine {
  public:
    explicit RenderEngine(GameEngine&, sf::RenderWindow&);
    void updateCamera();
    void render();
    sf::Vector2f mapPixelToWorld(sf::Vector2i pixel) const;

  private:
    sf::View gameView;
    sf::Sprite background;
    sf::RenderWindow &window;
    Configuration &configuration;
};
