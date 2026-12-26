//
// Created by Aidan on 12/26/2026.
//

#include "SpriteSheet.h"

void SpriteSheet::setupSheet(std::unique_ptr<sf::Shape> sprite) {
    shape = std::move(sprite);
    shape->setTexture(&texture);
    shape->setTextureRect(getFrame(sheet));
}

void SpriteSheet::render(sf::RenderTarget &target) const {
    if (shape != nullptr) target.draw(*shape);
}

void SpriteSheet::tick(const float deltaTime) {
    if (type != SpriteType::ANIMATED) return;

    sheet.frameTimer += deltaTime;

    while (sheet.frameTimer >= sheet.animation.frameTime) {
        sheet.frameTimer -= sheet.animation.frameTime;
        sheet.frame++;
        if (sheet.frame >= sheet.animation.frames) sheet.frame = 0;
    }

    shape->setTextureRect(getFrame(sheet));
}

void SpriteSheet::setPosition(const sf::Vector2f pos) const {
    shape->setPosition(pos);
}

void SpriteSheet::setRotation(const sf::Angle angle) const {
    shape->setRotation(angle);
}

void SpriteSheet::setScale(const sf::Vector2f scale) const {
    shape->setScale(scale);
}

sf::Vector2f SpriteSheet::getPosition() const {
    return shape->getPosition();
}

bool SpriteSheet::collides(const sf::Vector2f point) const {
    return shape->getGlobalBounds().contains(point);
}
