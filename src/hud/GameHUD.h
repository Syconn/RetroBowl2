//
// Created by Aidan on 12/21/2026.
//

#pragma once
#include "../engine/font/BitmapFont.h"
#include "SFML/Graphics/RenderWindow.hpp"

class GameHUD {
  public:
    explicit GameHUD(BitmapFont& font) : font(font) {}
    void render(sf::RenderWindow &window);

  private:
    float barHeight = 40.f;
    float padding = 12.f;

    BitmapFont& font;
};
