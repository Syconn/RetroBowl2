//
// Created by Aidan on 12/24/2026.
//

#include "ThrowPath.h"
#include "Football.h"

void ThrowPath::render(sf::RenderTarget &renderTarget) const {
    for (const auto& dot : pathCircles) renderTarget.draw(*dot.shape);
}

void ThrowPath::tick(const float deltaTime) {
    for (auto& [shape, phase, speed, minRadius, maxRadius] : pathCircles) {
        phase += deltaTime * speed;

        const float breathing = (std::sin(phase) + 1.f) / 2.f;
        const float radius = minRadius + (maxRadius - minRadius) * breathing;

        shape->setRadius(radius);
        shape->setOrigin({radius, radius});
    }
}

void ThrowPath::setup(const sf::Vector2f start, const sf::Vector2f end, const unsigned strength, const bool isBullet) {
    if (startPoint == start && endPoint == end && bullet == isBullet) return;

    pathCircles.clear();
    bullet = isBullet;
    startPoint = start;
    endPoint = end;

    const sf::Vector2f direction = end - start;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    const float spacing = SPACING + distance * 0.1f;
    const float accuracyScalar = 1.f / 3.f + (static_cast<float>(strength) - 1.f) / 9.f * (1.f / 2.f);
    const float arcHeight = 10.f * distance / static_cast<float>(isBullet ? BULLET_ARC : THROW_ARC);
    const int dotCount = std::max(1, static_cast<int>(distance / spacing));
    const int visibleDots = std::max(1, static_cast<int>(static_cast<float>(dotCount) * accuracyScalar));
    const int adjustedDots = visibleDots + static_cast<int>(static_cast<float>(dotCount - visibleDots) * 0.15f);

    for (int i = 0; i <= adjustedDots; i++) {
        const float progress = static_cast<float>(i) / static_cast<float>(adjustedDots) * accuracyScalar;
        const float arc = 4.f * arcHeight * progress * (1.f - progress);
        const sf::Vector2f position = start + direction * progress + sf::Vector2f{0.f, -arc};

        sf::CircleShape shape{1.f};
        shape.setFillColor(sf::Color::White);
        shape.setOutlineThickness(0.5f);
        shape.setOutlineColor(sf::Color::Black);
        shape.setPosition(position);

        PathDot dot;
        dot.shape = std::make_unique<sf::CircleShape>(shape);
        dot.phase = dist(gen);
        dot.speed = std::uniform_real_distribution(1.f, 2.f)(gen);
        pathCircles.emplace_back(std::move(dot));
    }
}
