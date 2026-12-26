//
// Created by Aidan on 12/26/2026.
//

#pragma once
#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/Graphics/Shape.hpp"
#include "TextureAtlas.h"

#include <string>

enum class SpriteType {
    STATIC, ANIMATED
};

struct AnimatedSpriteSheet : SpriteSheetData {
    unsigned char frame = 0;
    float frameTimer = 0;

    explicit AnimatedSpriteSheet(const SpriteSheetData& data): SpriteSheetData(data) {}
};

inline sf::IntRect getFrame(AnimatedSpriteSheet& sheet) {
    const unsigned short offsetX = sheet.animation.vertical ? 0 : sheet.frame * (sheet.animation.gap + sheet.size.x);
    const unsigned short offsetY = sheet.animation.vertical ? sheet.frame * (sheet.animation.gap + sheet.size.y) : 0;
    return {{sheet.start.x + offsetX, sheet.start.y + offsetY}, {sheet.size.x, sheet.size.y}};
}

class SpriteSheet {
public:
    SpriteSheet(TextureAtlas& atlas, const std::string& id, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), sheet(AnimatedSpriteSheet(atlas.getSheet(id))), type(type), shape(nullptr) {}
    SpriteSheet(TextureAtlas& atlas, const std::string& id, sf::Shape* shape, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), sheet(atlas.getSheet(id)), type(type), shape(shape) {}
    void setupSheet(std::unique_ptr<sf::Shape> sprite);
    void render(sf::RenderTarget&) const;
    void tick(float deltaTime);
    void setPosition(sf::Vector2f) const;
    void setRotation(sf::Angle) const;
    void setScale(sf::Vector2f) const;
    [[nodiscard]] sf::Vector2f getPosition() const;
    [[nodiscard]] bool collides(sf::Vector2f) const;
private:
    sf::Texture& texture;
    AnimatedSpriteSheet sheet;
    SpriteType type;
    std::unique_ptr<sf::Shape> shape;
};
