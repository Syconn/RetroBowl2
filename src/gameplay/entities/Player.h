//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../engine/resource/ShaderManager.h"
#include "../../engine/resource/textures/SpriteSheet.h"
#include "Entity.h"
#include "SFML/Graphics.hpp"

inline constexpr unsigned X_SIZE = 11, Y_SIZE = 18, PLAYER_JUKE = 5;
inline constexpr unsigned MAX_BULLET_DIST = 245, MAX_THROW_DIST = 315, MIN_BULLET_DIST = 100, MIN_THROW_DIST = 115;

struct PlayerBody {
    SpriteSheet visual;

    PlayerBody(TextureAtlas& atlas, const std::string& id, const std::function<std::string()> &func): visual(atlas, id, func) {}
};

enum class Position {
    QB, TE, RB, WR, DL, LB, DB, K
};

enum class AnimationState {
    STANDING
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

constexpr float getThrowDistance(const unsigned strength, const bool bullet) {
    const auto minThrow = bullet ? MIN_BULLET_DIST : MIN_THROW_DIST;
    const auto maxThrow = bullet ? MAX_BULLET_DIST : MAX_THROW_DIST;
    const auto scalar = (static_cast<float>(strength) - 1.f) / 9.f;

    return static_cast<float>(minThrow) + scalar * static_cast<float>(maxThrow - minThrow);
}

class Player : public Entity {
public:
    explicit Player(ShaderManager& shaders, TextureAtlas& atlas);
    void setPosition(sf::Vector2f position) const;
    sf::Vector2f getPosition() const;
    void render(sf::RenderTarget& target) override;
    void tick(float deltaTime) override;
    float getPlayerSpeed() const;
    std::string getAnimation();

    std::string getPositionName() const {
        return POSITION_NAMES[static_cast<int>(attributes.position)];
    }

    PlayerAttributes& getAttributes() {
        return attributes;
    }
private:
    ShaderManager& shaders;
    PlayerBody body;
    PlayerAttributes attributes{};
};