//
// Created by Aidan on 12/23/2026.
//

#include "Football.h"

void Football::render(sf::RenderTarget &renderTarget) {
    trail.render(renderTarget);
    renderTarget.draw(target);
    spriteSheet.render(renderTarget);
}

void Football::tick(const float deltaTime) {
    tickMoving(deltaTime);
}

bool Football::tickMoving(const float deltaTime) {
    elapsed += deltaTime;

    if (elapsed < duration) {
        const float progress = elapsed / duration;

        const sf::Vector2f direction = endPoint - startPoint;
        const sf::Vector2f position = startPoint + direction * progress;

        const float arc = 4.f * arcHeight * progress * (1.f - progress);
        const float arcSlope = 4.f * arcHeight * (2.f * progress - 1.f);
        const float tilt = std::atan(arcSlope / direction.length()) * 180.f / 3.14159265f;
        const float scale = arcHeight > 0.f ? 1.f + 0.65f * (arc / arcHeight) : 1.f;

        spriteSheet.setPosition({position.x, position.y - arc});
        spriteSheet.setRotation(sf::degrees(baseAngle - tilt));
        spriteSheet.setScale({scale, scale});

        spriteSheet.tick(deltaTime);

        trail.tick(deltaTime);
        trail.update(spriteSheet.getPosition(), deltaTime);
        return true;
    }

    target.setOutlineColor(sf::Color::Red);
    trail.clear();
    bounce.bouncing = true;
    bounce.bounceElapsed += deltaTime;

    if ((endPoint - startPoint).lengthSquared() == 0.f) return false;

    const float progress = std::min(bounce.bounceElapsed / bounce.bounceDuration, 1.f);
    const sf::Vector2f direction = (endPoint - startPoint).normalized();
    const float bounceDistance = 20.f * progress;
    const sf::Vector2f bouncePosition = endPoint + direction * bounceDistance;
    const float bounceProg = 4.f * bounce.bounceHeight * progress * (1.f - progress);
    const float spinAngle = 460.f * progress;
    const float finalAngle = baseAngle + spinAngle;

    spriteSheet.setPosition({bouncePosition.x, bouncePosition.y - bounceProg});
    spriteSheet.setRotation(sf::degrees(finalAngle * (1.f - progress)));
    spriteSheet.setScale({1.f, 1.f});

    return progress < 1.f;
}

void Football::toss(const sf::Vector2f start, const sf::Vector2f end, const bool bullet) {
    const float dist = (end - start).length();
    const float normalStrength = std::clamp(dist / 300.f, 0.f, 0.5f);
    const float strength = bullet ? 1.f : normalStrength;
    trail.setStrength(strength);
    trail.clear();

    spriteSheet.setPosition(start);
    target.setPosition(end - sf::Vector2f{1.5f, 1.5f});
    target.setOutlineColor(sf::Color::Yellow);

    const sf::Vector2f direction = end - start;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    startPoint = start;
    endPoint = end;
    isBullet = bullet;
    elapsed = 0.f;
    arcHeight = 10.f * distance / static_cast<float>(isBullet ? BULLET_ARC : THROW_ARC);
    duration = distance / static_cast<float>(isBullet ? BULLET_SPEED : THROW_SPEED);
    baseAngle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
    bounce.bouncing = false;
    bounce.bounceElapsed = 0.f;

    spriteSheet.setRotation(sf::degrees(baseAngle));
}

bool Football::collides(const sf::Vector2f point) const {
    return spriteSheet.collides(point);
}
