//
// Created by Aidan on 12/20/2026.
//

#include "Player.h"

#include "../../engine/GameEngine.h"
#include "SFML/Graphics/RenderTarget.hpp"

Player::Player(ResourceManager& resources) : shaders(resources.getShaders()), uniform(resources.getData()), body(resources.getAtlas(), "spritesheets/player.png", [this] {
    return getAnimation();
}) {
    sf::RectangleShape shape({X_SIZE, Y_SIZE});
    shape.setOrigin(shape.getGeometricCenter());
    shape.setScale({-1.f, 1.f});
    body.visual.setupSheet(std::make_unique<sf::RectangleShape>(shape));
    uniform.randomTeam();
}

void Player::setPosition(const sf::Vector2f position) const {
    body.visual.setPosition(position);
}

sf::Vector2f Player::getPosition() const {
    return body.visual.getPosition();
}

void Player::render(sf::RenderTarget &target) {
    body.visual.render(target, shaders.playerMaskShader(uniform));
}

void Player::tick(const float deltaTime) {
    auto updatePosition = getPosition();
    updatePosition -= {getSpeed() * deltaTime, 0.f};

    // if (engine.getInputHandler().userJukeUp()) updatePosition.y -= PLAYER_JUKE;
    // if (engine.getInputHandler().userJukeDown()) updatePosition.y += PLAYER_JUKE;

    if (updatePosition.x < 139 || updatePosition.x > 1150 || updatePosition.y > 218 || updatePosition.y < 65) return;
    setPosition(updatePosition);
    // engine.getSettings().view.xView = updatePosition.x;
}

float Player::getThrowDistance(const bool bullet) const {
    const auto minThrow = bullet ? MIN_BULLET_DIST : MIN_THROW_DIST;
    const auto maxThrow = bullet ? MAX_BULLET_DIST : MAX_THROW_DIST;
    const auto scalar = (static_cast<float>(attributes.strength) - 1.f) / 9.f;

    return static_cast<float>(minThrow) + scalar * static_cast<float>(maxThrow - minThrow);
}

float Player::getSpeed() const {
    const float minSpeed = getMaxSpeed() / 2.0f;
    const float scale = static_cast<float>(attributes.speed - 1) / 9.0f;
    return minSpeed + (getMaxSpeed() - minSpeed) * scale;
}

float Player::getMaxSpeed() const {
    switch (attributes.position) {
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

std::string Player::getAnimation() {
    return "QB_STAND";
}

void Player::randomUniform() {
    uniform.randomTeam();
}
