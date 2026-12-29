//
// Created by Aidan on 12/29/2026.
//

#include "FootballTrail.h"

#include "SFML/Graphics/CircleShape.hpp"

#include <algorithm>

void FootballTrail::update(const sf::Vector2f position, const float deltaTime) {
    sampleTimer += deltaTime;

    while (sampleTimer >= SAMPLE_TIME) {
        sampleTimer -= SAMPLE_TIME;
        points.push_back({position, 0.f});
    }
}

void FootballTrail::tick(const float deltaTime) {
    for (auto &[pos, age] : points) age += deltaTime;

    points.erase(std::remove_if(points.begin(), points.end(), [this](const TrailPoint& point) {
        return point.age >= lifetime;
    }),points.end());
}

void FootballTrail::render(sf::RenderTarget& target) {
    for (const auto& point : points) {
        const float progress = point.age / lifetime;
        const float alpha = 1.f - progress;
        const float currentRadius = radius * alpha;

        sf::CircleShape circle(currentRadius);
        circle.setOrigin(circle.getGeometricCenter());
        circle.setPosition(point.position);

        circle.setFillColor({
            255,
            220,
            70,
            static_cast<std::uint8_t>(255 * alpha)
        });

        target.draw(circle);
    }
}

void FootballTrail::setStrength(const float s) {
    strength = std::clamp(s, 0.f, 1.f);
    lifetime = 0.08f + this->strength * 0.17f;
    radius = 1.5f + this->strength * 2.5f;
}

void FootballTrail::clear() {
    points.clear();
    sampleTimer = 0.f;
}