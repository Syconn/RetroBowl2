//
// Created by Aidan on 12/24/2026.
//

#pragma once
#include "SFML/Graphics/RenderTarget.hpp"

class Entity {
public:
    virtual ~Entity() = default;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void tick(float deltaTime) = 0;
};