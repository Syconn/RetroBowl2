//
// Created by Aidan on 12/29/2026.
//

#pragma once
#include "Entity.h"

#include <vector>

inline constexpr float SAMPLE_TIME = 0.025f;
inline constexpr float LIFETIME = 0.18f;

struct TrailPoint {
    sf::Vector2f position;
    float age = 0.f;
};

class FootballTrail : Entity {
public:
    void tick(float deltaTime) override;
    void render(sf::RenderTarget& target) override;
    void update(sf::Vector2f, float);
    void setStrength(float);
    void clear();
private:
    float sampleTimer = 0.f;
    float lifetime = 0.08f;
    float radius = 2.f;
    float strength = 0.f;
    std::vector<TrailPoint> points;
};
