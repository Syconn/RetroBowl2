//
// Created by Aidan on 12/24/2026.
//

#pragma once
#include "Entity.h"
#include "SFML/Graphics/CircleShape.hpp"

#include <memory>

inline constexpr unsigned SPACING = 2;

class ThrowPath : public Entity {
public:
    ThrowPath() {
        target.setRadius(1.f);
        target.setFillColor(sf::Color::White);
    }
    void setPosition(sf::Vector2f) override {}
    [[nodiscard]] sf::Vector2f getPosition() const override { return sf::Vector2f{}; }
    void render(sf::RenderTarget& renderTarget) const override;
    void tick(float deltaTime) override;
    void setup(sf::Vector2f, sf::Vector2f, bool isBullet);
private:
    sf::Vector2f startPoint;
    sf::Vector2f endPoint;
    bool bullet;
    sf::CircleShape target;
    std::vector<std::unique_ptr<sf::CircleShape>> pathCircles;
};
