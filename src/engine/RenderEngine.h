//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include <SFML/Graphics.hpp>

#include "../util/Settings.h"

inline constexpr float VIEW_WIDTH = 475.f;
inline constexpr float VIEW_HEIGHT = 230.f;
inline constexpr float Y_VIEW = 150.f;

class RenderEngine {
  public:
    explicit RenderEngine(sf::RenderWindow &window, Settings &settings);
    void updateCamera();
    void render();
    sf::Vector2f mapPixelToWorld(sf::Vector2i pixel) const;

  private:
    sf::View gameView;
    sf::RenderWindow &window;

    Settings &settings;

    //TODO TEMP
    sf::Texture backgroundTexture;
    sf::Sprite background;
};
