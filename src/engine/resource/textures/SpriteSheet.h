//
// Created by Aidan on 12/26/2026.
//

#pragma once
#include "../TextureAtlas.h"
#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/Graphics/Shape.hpp"

#include <string>
#include <utility>

enum class SpriteType {
    STATIC, ANIMATED
};

struct AnimatedSpriteSheet : SpriteSheetData {
    unsigned short selection = 0;
    unsigned char frame = 0;
    float frameTimer = 0;

    explicit AnimatedSpriteSheet(const SpriteSheetData& data): SpriteSheetData(data) {}
    explicit AnimatedSpriteSheet(const SpriteSheetData& data, const unsigned short selection): SpriteSheetData(data), selection(selection) {}
};

class SpriteSheet {
public:
    SpriteSheet(TextureAtlas& atlas, const std::string& id, std::function<std::string()> state, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), stateFunc(std::move(state)), sheet(AnimatedSpriteSheet(atlas.getSheet(id))), type(type), shape(nullptr) {}
    SpriteSheet(TextureAtlas& atlas, const std::string& id, std::string state, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), state(std::move(state)), sheet(AnimatedSpriteSheet(atlas.getSheet(id))), type(type), shape(nullptr) {}
    SpriteSheet(TextureAtlas& atlas, const std::string& id, const unsigned short selection, const SpriteType type = SpriteType::STATIC): texture(atlas.getTexture(id)), sheet(AnimatedSpriteSheet(atlas.getSheet(id), selection)), type(type), shape(nullptr) {}
    void setupSheet(std::unique_ptr<sf::Shape> sprite);
    void render(sf::RenderTarget&) const;
    void render(sf::RenderTarget&, const sf::RenderStates &) const;
    void tick(float deltaTime);
    Animation& getAnimation();
    sf::IntRect getFrame();
    void setPosition(sf::Vector2f) const;
    void setRotation(sf::Angle) const;
    void setScale(sf::Vector2f) const;
    [[nodiscard]] sf::Vector2f getPosition() const;
    [[nodiscard]] bool collides(sf::Vector2f) const;
private:
    sf::Texture& texture;
    std::function<std::string()> stateFunc;
    std::string state;
    AnimatedSpriteSheet sheet;
    SpriteType type;
    std::unique_ptr<sf::Shape> shape;
};
