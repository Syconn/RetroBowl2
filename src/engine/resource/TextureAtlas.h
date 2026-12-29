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

struct Animation {
    sf::Vector2i start;
    sf::Vector2i size;
    float frameTime = 0.0f;
    unsigned short frames = 1;
    unsigned short gap = 0;
    bool vertical = true;
};

namespace sf {
    inline void from_json(const nlohmann::json& j, Vector2i& v) {
        j.at(0).get_to(v.x);
        j.at(1).get_to(v.y);
    }
}

inline void from_json(const nlohmann::json& j, Animation& a) {
    a.start = j.value("start", sf::Vector2i{0, 0});
    a.size = j.value("size", sf::Vector2i{0, 0});
    a.frameTime = j.value("frameTime", 0.0f);
    a.frames = j.value("frames", static_cast<unsigned short>(1));
    a.gap = j.value("gap", static_cast<unsigned short>(0));
    a.vertical = j.value("vertical", true);
}

struct SpriteSheetData : Sprite {
    std::unordered_map<std::string, Animation> animations;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Sprite, texture)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpriteSheetData, texture, animations)

inline std::string loadTexturePath(const Sprite& sprite) {
    return "resources/assets/" + sprite.texture;
}

class TextureAtlas {
public:
    void load(const nlohmann::json&);
    sf::Texture& getTexture(const std::string&);
    SpriteSheetData& getSheet(const std::string&);
private:
    void loadTexture(const nlohmann::json&);
    void loadSprite(const nlohmann::json&);
    std::unordered_map<std::string, sf::Texture> atlas;
    std::unordered_map<std::string, SpriteSheetData> spriteSheets;
};
