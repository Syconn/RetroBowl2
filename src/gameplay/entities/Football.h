//
// Created by Aidan on 12/23/2026.
//

#pragma once
#include "Entity.h"
#include "SFML/Graphics/RectangleShape.hpp"

constexpr unsigned WIDTH = 6, HEIGHT = 3;
constexpr float THROW_SPEED = 140.f, BULLET_SPEED = 180.f;

inline bool moveTowards(sf::Vector2f& position, const sf::Vector2f start, const sf::Vector2f end, const float speed, const float deltaTime) {
    const sf::Vector2f direction = end - position;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    const float step = speed * deltaTime;

    if (distance <= step || distance == 0.f) {
        position = end;
        return true;
    }

    position += direction / distance * step;
    return false;
}

class Football : public Entity {
public:
    void setPosition(sf::Vector2f position) override;
    [[nodiscard]] sf::Vector2f getPosition() const override;
    void render(sf::RenderTarget& target) const override;
    void tick(float deltaTime) override;
    bool tickMoving(float deltaTime);
    void toss(sf::Vector2f start, sf::Vector2f end, bool bullet);
    bool collides(sf::Vector2f point) const;
private:
    sf::RectangleShape shape{{WIDTH, HEIGHT}};
    sf::Vector2f startPoint;
    sf::Vector2f endPoint;
    bool isBullet{};
    float baseAngle{};
    float elapsed{};
    float duration{};
    float arcHeight = 20.f; // Use to determine catchability, make extreme for kickoffs
};
