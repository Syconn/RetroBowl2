//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include <SFML/Graphics.hpp>

#include "../gameplay/Player.h"

inline constexpr float VIEW_WIDTH = 475.f;
inline constexpr float VIEW_HEIGHT = 230.f;

class RenderEngine {
public:
    explicit RenderEngine(sf::RenderWindow& window);
    void moveCamera(float amount);
    void render() const;
private:
    sf::View gameView;
    sf::RenderWindow& window;

    Player player;
    sf::Texture backgroundTexture;
    sf::Sprite background;
};
