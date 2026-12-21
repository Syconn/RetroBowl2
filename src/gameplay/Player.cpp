//
// Created by Aidan on 12/20/2026.
//

#include "Player.h"

#include "SFML/Graphics/RenderTarget.hpp"

Player::Player() {
    visual.body.setSize({50.f, 120.f});
    visual.body.setFillColor(sf::Color::Green);
}

void Player::render(sf::RenderTarget& target) const {
    target.draw(visual.body);
}

void Player::tick(float deltaTime) {

}