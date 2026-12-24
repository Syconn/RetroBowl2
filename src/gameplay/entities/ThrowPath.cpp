//
// Created by Aidan on 12/24/2026.
//

#include "ThrowPath.h"

#include "Football.h"

void ThrowPath::render(sf::RenderTarget &renderTarget) const {
    renderTarget.draw(target);

    for (const auto & circle : pathCircles) renderTarget.draw(*circle);
}

void ThrowPath::tick(float deltaTime) {

}

void ThrowPath::setup(const sf::Vector2f start, const sf::Vector2f end, const bool isBullet) {
    if (startPoint == start && endPoint == end && bullet == isBullet) return;

    pathCircles.clear();
    target.setPosition(end);
    startPoint = start;
    endPoint = end;

    const sf::Vector2f direction = end - start;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    const float spacing = SPACING + distance * 0.1f;
    const int dotCount = std::max(1, static_cast<int>(distance / spacing));
    const float arcHeight = 10.f * distance / static_cast<float>(isBullet ? BULLET_ARC : THROW_ARC);

    for (int i = 0; i <= dotCount; i++) {
        const float progress = static_cast<float>(i) / static_cast<float>(dotCount);
        const float arc = 4.f * arcHeight * progress * (1.f - progress);
        const sf::Vector2f position = (start + direction * progress) + sf::Vector2f{0.f, -arc};

        sf::CircleShape shape{1.f};
        shape.setFillColor(sf::Color::White);
        shape.setPosition({600.f, 150.f});
        shape.setOutlineThickness(0.5f);
        shape.setOutlineColor(sf::Color::Black);
        shape.setPosition(position);

        pathCircles.emplace_back(std::make_unique<sf::CircleShape>(shape));
    }
}
