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

void Football::render(sf::RenderTarget &target) const {
    target.draw(shape);
}

void Football::tick(const float deltaTime) {
    tickMoving(deltaTime);
}

bool Football::tickMoving(const float deltaTime) {
    auto position = shape.getPosition();
    const bool reachedEnd = moveTowards(position, startPoint, endPoint, isBullet ? BULLET_SPEED : THROW_SPEED, deltaTime);
    shape.setPosition(position);
    return !reachedEnd;
}

void Football::toss(const sf::Vector2f start, const sf::Vector2f end, bool bullet) {
    shape.setPosition(start);
    const sf::Vector2f direction = end - start;
    const float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
    shape.setRotation(sf::degrees(angle));
    startPoint = start;
    endPoint = end;
    isBullet = bullet;
}

bool Football::collides(const sf::Vector2f point) const {
    return shape.getGlobalBounds().contains(point);
}
