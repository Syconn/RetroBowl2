//
// Created by Aidan on 12/23/2026.
//

#pragma once
#include "../../engine/resource/TextureAtlas.h"
#include "../../engine/resource/textures/SpriteSheet.h"
#include "Entity.h"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"

constexpr unsigned WIDTH = 6, HEIGHT = 3;
constexpr unsigned THROW_SPEED = 140, BULLET_SPEED = 285;
constexpr unsigned THROW_ARC = 80, BULLET_ARC = 250;

inline bool moveTowards(sf::Vector2f &position, const sf::Vector2f end, const float speed, const float deltaTime) {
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

struct Bounce {
    bool bouncing = false;
    float bounceElapsed = 0.f;
    float bounceDuration = 0.4f;
    float bounceHeight = 12.f;
};

enum class Type {
    DEFAULT, BROWN, FULL_LACES, NO_LACES, BLACK, HALF_LACES, WHITE
};

class Football : public Entity {
public:
    explicit Football(TextureAtlas& atlas, const Type type = Type::DEFAULT): spriteSheet(atlas, "spritesheets/football.png", static_cast<unsigned short>(type), SpriteType::ANIMATED), type(type) {
        sf::RectangleShape shape{{WIDTH, HEIGHT}};
        shape.setOrigin(shape.getGeometricCenter());
        spriteSheet.setupSheet(std::make_unique<sf::RectangleShape>(shape));

        target.setFillColor(sf::Color::Transparent);
        target.setOutlineThickness(1.f);
    }
    void setPosition(sf::Vector2f) override;
    [[nodiscard]] sf::Vector2f getPosition() const override;
    void render(sf::RenderTarget&) override;
    void tick(float deltaTime) override;
    bool tickMoving(float deltaTime);
    void toss(sf::Vector2f start, sf::Vector2f end, bool bullet);
    bool collides(sf::Vector2f point) const;
private:
    SpriteSheet spriteSheet;
    sf::CircleShape target{2};
    sf::Vector2f startPoint;
    sf::Vector2f endPoint;
    Bounce bounce;
    Type type;
    bool isBullet{};
    float baseAngle{};
    float elapsed{};
    float duration{};
    float arcHeight = 20.f; // Use to determine catchability, make extreme for kickoffs
};
