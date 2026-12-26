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

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Sprite, texture)

inline std::string loadTexturePath(const Sprite& sprite) {
    return "resources/assets/" + sprite.texture;
}

class TextureAtlas {
public:
    void loadTexture(const nlohmann::json&);
    sf::Texture& getTexture(const std::string&);
private:
    void loadSprite(const nlohmann::json&);
    std::unordered_map<std::string, sf::Texture> atlas;
};
