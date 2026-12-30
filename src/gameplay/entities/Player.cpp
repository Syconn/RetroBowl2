//
// Created by Aidan on 12/20/2026.
//

#include "Player.h"
#include "SFML/Graphics/RenderTarget.hpp"

Player::Player(TextureAtlas& atlas) : body(atlas, "spritesheets/player.png", [this] {
    return getAnimation();
}), attributes() {
    sf::RectangleShape shape({X_SIZE, Y_SIZE});
    shape.setOrigin(shape.getGeometricCenter());
    shape.setScale({-1.f, 1.f});
    body.visual.setupSheet(std::make_unique<sf::RectangleShape>(shape));
}

void Player::setPosition(const sf::Vector2f position) const {
    body.visual.setPosition(position);
}

sf::Vector2f Player::getPosition() const {
    return body.visual.getPosition();
}

void Player::render(sf::RenderTarget &target) {
    body.visual.render(target);
}

float Player::getPlayerSpeed() const {
    return getSpeed(getMaxSpeed(attributes.position), attributes.speed);
}

void Player::tick(const float deltaTime) {
    auto updatePosition = getPosition();
    updatePosition -= {getPlayerSpeed() * deltaTime, 0.f};

    // if (engine.getInputHandler().userJukeUp()) updatePosition.y -= PLAYER_JUKE;
    // if (engine.getInputHandler().userJukeDown()) updatePosition.y += PLAYER_JUKE;

    if (updatePosition.x < 139 || updatePosition.x > 1150 || updatePosition.y > 218 || updatePosition.y < 65) return;
    setPosition(updatePosition);
    // engine.getSettings().view.xView = updatePosition.x;
}

std::string Player::getAnimation() {
    return "QB_STAND";
}
