//
// Created by Aidan on 12/23/2026.
//

#include "Football.h"

void Football::setPosition(const sf::Vector2f position) {
    shape.setPosition(position);
}

sf::Vector2f Football::getPosition() const {
    return shape.getPosition();
}

void Football::render(sf::RenderTarget &renderTarget) const {
    renderTarget.draw(target);
    renderTarget.draw(shape);
}

void Football::tick(const float deltaTime) {
    tickMoving(deltaTime);
}

bool Football::tickMoving(const float deltaTime) {
    elapsed += deltaTime;

    const float progress = std::min(elapsed / duration, 1.f);
    const sf::Vector2f position = startPoint + (endPoint - startPoint) * progress;
    const float arc = 4.f * arcHeight * progress * (1.f - progress);
    const float arcSlope = 4.f * arcHeight * (2.f * progress - 1.f);
    const float tilt = std::atan(arcSlope / (endPoint - startPoint).length()) * 180.f / 3.14159265f;
    const float scale = 1.f + 0.65f * (arc / arcHeight);

    shape.setPosition({position.x, position.y - arc});
    shape.setRotation(sf::degrees(baseAngle - tilt));
    shape.setScale({scale, scale});

    return progress < 1.f;
}

void Football::toss(const sf::Vector2f start, const sf::Vector2f end, const bool bullet) {
    shape.setPosition(start);
    target.setPosition(end - sf::Vector2f{1.5f, 1.5f});

    const sf::Vector2f direction = end - start;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    startPoint = start;
    endPoint = end;
    isBullet = bullet;
    elapsed = 0.f;
    arcHeight = 10.f * distance / static_cast<float>(isBullet ? BULLET_ARC : THROW_ARC);
    duration = distance / static_cast<float>(isBullet ? BULLET_SPEED : THROW_SPEED);
    baseAngle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;

    shape.setRotation(sf::degrees(baseAngle));
}

bool Football::collides(const sf::Vector2f point) const {
    return shape.getGlobalBounds().contains(point);
}
