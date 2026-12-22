//
// Created by Aidan on 12/21/2026.
//

#pragma once
#include "../engine/font/BitmapFont.h"
#include "SFML/Graphics/RenderWindow.hpp"

class GameManager;
class GameHUD {
  public:
    explicit GameHUD(BitmapFont& font, GameManager& manager) : font(font), manager(manager) {}
    void render(sf::RenderWindow &window);

  private:
    float barHeight = 40.f;
    float padding = 12.f;

    BitmapFont& font;
    GameManager& manager;
};
