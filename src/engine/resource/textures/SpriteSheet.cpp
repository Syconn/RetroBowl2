//
// Created by Aidan on 12/26/2026.
//

#include "SpriteSheet.h"

#include "SFML/Graphics/Sprite.hpp"

#include <utility>

void SpriteSheet::setupSheet(std::unique_ptr<sf::Shape> unique) {
    shape = std::move(unique);
    shape->setTexture(&texture);
    shape->setTextureRect(getFrame());
}

void SpriteSheet::setupTexture() {
    sprite = std::make_unique<sf::Sprite>(sf::Sprite{texture, getFrame()});
}

void SpriteSheet::render(sf::RenderTarget &target) const {
    render(target, sf::RenderStates::Default);
}

void SpriteSheet::render(sf::RenderTarget &target, const sf::RenderStates &shader) const {
    if (shape != nullptr) target.draw(*shape, shader);
    if (sprite != nullptr) target.draw(*sprite, shader);
}

void SpriteSheet::tick(const float deltaTime) {
    if (type != SpriteType::ANIMATED) return;

    const auto anim = getAnimation();
    sheet.frameTimer += deltaTime;
    while (sheet.frameTimer >= anim.frameTime) {
        sheet.frameTimer -= anim.frameTime;
        sheet.frame++;
        if (sheet.frame >= anim.frames) sheet.frame = 0;
    }

    shape->setTextureRect(getFrame());
}

Animation& SpriteSheet::getAnimation() {
    const auto anim = stateFunc ? stateFunc() : state;
    const auto it = sheet.animations.find(anim);
    if (it == sheet.animations.end()) throw std::runtime_error("Sprite Sheet h: Animation not found for state: " + anim);
    return it->second;
}

sf::IntRect SpriteSheet::getFrame() {
    const auto anim = getAnimation();
    const unsigned short offsetX = anim.vertical ? (anim.size.x + anim.gap) * sheet.selection : sheet.frame * (anim.gap + anim.size.x);
    const unsigned short offsetY = anim.vertical ? sheet.frame * (anim.gap + anim.size.y) : (anim.size.y + anim.gap) * sheet.selection;
    return {{anim.start.x + offsetX, anim.start.y + offsetY}, {anim.size.x, anim.size.y}};
}

void SpriteSheet::setState(std::string newState) {
    state = std::move(newState);
}

void SpriteSheet::setPosition(const sf::Vector2f pos) const {
    if (shape) shape->setPosition(pos);
    if (sprite) sprite->setPosition(pos);
}

void SpriteSheet::setRotation(const sf::Angle angle) const {
    shape->setRotation(angle);
}

void SpriteSheet::setScale(const sf::Vector2f scale) const {
    shape->setScale(scale);
}

sf::Vector2f SpriteSheet::getPosition() const {
    if (shape) return shape->getPosition();
    if (sprite) return sprite->getPosition();
    return shape->getPosition();
}

bool SpriteSheet::collides(const sf::Vector2f point) const {
    return shape->getGlobalBounds().contains(point);
}
