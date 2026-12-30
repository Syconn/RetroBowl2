//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../engine/resource/ShaderManager.h"
#include "../../engine/resource/textures/SpriteSheet.h"
#include "../../util/PlayerBody.h"
#include "../../util/PlayerUniform.h"
#include "Entity.h"
#include "SFML/Graphics.hpp"

inline constexpr unsigned X_SIZE = 11, Y_SIZE = 18, PLAYER_JUKE = 5;
inline constexpr unsigned MAX_BULLET_DIST = 245, MAX_THROW_DIST = 315, MIN_BULLET_DIST = 100, MIN_THROW_DIST = 115;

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

inline float getStarRating(const unsigned stat) {
    const float value = 0.5f + static_cast<float>(stat - 1) / 9.0f * 4.5f;
    return std::round(value * 2.0f) / 2.0f;
}

class Player : public Entity {
public:
    explicit Player(ResourceManager&);
    void setPosition(sf::Vector2f) const;
    sf::Vector2f getPosition() const;
    void render(sf::RenderTarget&) override;
    void tick(float) override;
    std::string getAnimation();
    float getSpeed() const;
    float getThrowDistance(bool bullet) const;
    float getMaxSpeed() const;
    void randomUniform();

    std::string getPositionName() const {
        return POSITION_NAMES[static_cast<int>(attributes.position)];
    }

    PlayerAttributes& getAttributes() {
        return attributes;
    }
private:
    ShaderManager& shaders;
    PlayerUniform uniform;
    PlayerBody body;
    PlayerAttributes attributes{};
};