//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "Entity.h"
#include "SFML/Graphics.hpp"

inline constexpr unsigned int X_SIZE = 11;
inline constexpr unsigned int Y_SIZE = 18;
inline constexpr float PLAYER_JUKE = 5.f;

struct PlayerVisual {
    sf::RectangleShape body;
};

enum class Position {
    QB, TE, RB, WR, DL, LB, DB, K
};

enum class MovementMode {
    OFFENSE, DEFENSE, SPECIAL_TEAMS
};

struct GameAttributes {
    float gameStamina;
    bool hasBall;
    MovementMode mode;
};

struct PlayerAttributes {
    std::string name;
    std::string state;
    std::string college;
    int age;
    float health;

    // 1-10
    unsigned special = 5; // Throw Accuracy (View of Dist between X->Y), Catching, Blocking, Tackling, etc
    unsigned strength = 5; // Max Throw Distance
    unsigned speed = 5;
    unsigned stamina = 5;

    Position position;
    GameAttributes gameAttributes;
};

inline constexpr const char* POSITION_NAMES[] = {
    "QB", "TE", "RB", "WR", "DL", "LB", "DB", "K"
};

constexpr float getMaxSpeed(const Position position) {
    switch (position) {
        case Position::K:
        case Position::DL:
        case Position::QB: return 37.0f;
        case Position::LB:
        case Position::TE: return 39.0f;
        case Position::WR: return 45.0f;
        case Position::RB:
        case Position::DB: return 41.5f;
    }

    return 0.0f;
}

constexpr float getStarRating(const unsigned stat) {
    const float value = 0.5f + static_cast<float>(stat - 1) / 9.0f * 4.5f;
    return std::round(value * 2.0f) / 2.0f;
}

constexpr float getSpeed(const float maxSpeed, const unsigned starRating) {
    const float minSpeed = maxSpeed / 2.0f;
    const float scale = static_cast<float>(starRating - 1) / 9.0f;
    return minSpeed + (maxSpeed - minSpeed) * scale;
}

class Player : public Entity {
public:
    Player();
    void setPosition(sf::Vector2f position) override;
    sf::Vector2f getPosition() const override;
    void render(sf::RenderTarget& target) const override;
    void tick(float deltaTime) override;
    float getPlayerSpeed() const;

    std::string getPositionName() const {
        return POSITION_NAMES[static_cast<int>(attributes.position)];
    }

    PlayerAttributes& getAttributes() {
        return attributes;
    }
private:
    PlayerVisual visual;
    PlayerAttributes attributes;
};