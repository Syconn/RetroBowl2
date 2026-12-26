//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include "SFML/Graphics/Texture.hpp"
#include "nlohmann/json.hpp"
#include <unordered_map>

struct Sprite {
    std::string texture;
};

struct Vec2 {
    unsigned short x = 0;
    unsigned short y = 0;
};

struct Animation {
    float frameTime = 0.0f;
    unsigned short frames = 1;
    unsigned short gap = 0;
    bool vertical = true;
};

struct SpriteSheetData : Sprite {
    Vec2 start;
    Vec2 size;
    Animation animation;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Sprite, texture)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Vec2, x, y)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Animation, frameTime, frames, gap, vertical)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpriteSheetData, texture, start, size, animation)

inline std::string loadTexturePath(const Sprite& sprite) {
    return "resources/assets/" + sprite.texture;
}

class TextureAtlas {
public:
    void loadTexture(const nlohmann::json&);
    sf::Texture& getTexture(const std::string&);
    SpriteSheetData& getSheet(const std::string&);
private:
    void loadSprite(const nlohmann::json&);
    void loadSpriteSheet(const nlohmann::json&);
    std::unordered_map<std::string, sf::Texture> atlas;
    std::unordered_map<std::string, SpriteSheetData> spriteSheets;
};
