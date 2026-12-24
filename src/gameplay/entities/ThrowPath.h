//
// Created by Aidan on 12/24/2026.
//

#pragma once
#include "Entity.h"
#include "SFML/Graphics/CircleShape.hpp"

#include <memory>
#include <random>

struct PathDot {
    std::unique_ptr<sf::CircleShape> shape;
    float phase = 0.f;
    float speed = 1.f;
    float minRadius = 0.5f;
    float maxRadius = 1.f;
};

inline constexpr unsigned SPACING = 1;

class ThrowPath : public Entity {
public:
    ThrowPath(): gen(rd()) {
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
    bool bullet{};
    sf::CircleShape target;
    std::vector<PathDot> pathCircles;
    std::random_device rd;
    std::mt19937 gen;
    std::uniform_real_distribution<float> dist{1.f, 1.5f};
};
