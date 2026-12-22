//
// Created by Aidan on 12/20/2026.
//

#include "Player.h"
#include "SFML/Graphics/RenderTarget.hpp"

Player::Player() : attributes() {
    visual.body.setSize({X_SIZE, Y_SIZE});
    visual.body.setFillColor(sf::Color::Blue);
}

void Player::setPosition(const sf::Vector2f position) {
    visual.body.setPosition(position);
}

sf::Vector2f Player::getPosition() const {
    return visual.body.getPosition();
}

void Player::render(sf::RenderTarget &target) const {
    target.draw(visual.body);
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