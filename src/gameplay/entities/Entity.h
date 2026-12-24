//
// Created by Aidan on 12/24/2026.
//

#pragma once
#include "SFML/Graphics/RenderTarget.hpp"

class Entity {
public:
    virtual ~Entity() = default;
    virtual void setPosition(sf::Vector2f position) = 0;
    [[nodiscard]] virtual sf::Vector2f getPosition() const = 0;
    virtual void render(sf::RenderTarget& target) const = 0;
    virtual void tick(float deltaTime) = 0;
};