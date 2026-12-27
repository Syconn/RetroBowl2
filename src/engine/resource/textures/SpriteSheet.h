//
// Created by Aidan on 12/26/2026.
//

#pragma once
#include "../TextureAtlas.h"
#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/Graphics/Shape.hpp"

#include <string>

enum class SpriteType {
    STATIC, ANIMATED
};

struct AnimatedSpriteSheet : SpriteSheetData {
    unsigned short selection = 0;
    unsigned char frame = 0;
    float frameTimer = 0;

    explicit AnimatedSpriteSheet(const SpriteSheetData& data): SpriteSheetData(data) {}
    explicit AnimatedSpriteSheet(const SpriteSheetData& data, unsigned short selection): SpriteSheetData(data), selection(selection) {}
};

inline sf::IntRect getFrame(AnimatedSpriteSheet& sheet) {
    const unsigned short offsetX = sheet.animation.vertical ? (sheet.size.x + sheet.animation.gap) * sheet.selection : sheet.frame * (sheet.animation.gap + sheet.size.x);
    const unsigned short offsetY = sheet.animation.vertical ? sheet.frame * (sheet.animation.gap + sheet.size.y) : (sheet.size.y + sheet.animation.gap) * sheet.selection;
    return {{sheet.start.x + offsetX, sheet.start.y + offsetY}, {sheet.size.x, sheet.size.y}};
}

class SpriteSheet {
public:
    SpriteSheet(TextureAtlas& atlas, const std::string& id, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), sheet(AnimatedSpriteSheet(atlas.getSheet(id))), type(type), shape(nullptr) {}
    SpriteSheet(TextureAtlas& atlas, const std::string& id, const unsigned short selection, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), sheet(AnimatedSpriteSheet(atlas.getSheet(id), selection)), type(type), shape(nullptr) {}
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
