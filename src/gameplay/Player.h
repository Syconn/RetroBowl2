//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "SFML/Graphics/RectangleShape.hpp"

struct PlayerVisual {
    sf::RectangleShape body;
};

class Player {
public:
    Player();
    void render(sf::RenderTarget& target) const;
    void tick(float deltaTime);
private:
    PlayerVisual visual;
};