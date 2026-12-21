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

void Player::render(sf::RenderTarget &target) const {
    target.draw(visual.body);
}

void Player::tick(float deltaTime) {

}