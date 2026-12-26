//
// Created by Aidan on 12/25/2026.
//

#include "TextureAtlas.h"

#include "SFML/System/Exception.hpp"

#include <iostream>

void TextureAtlas::loadTexture(const nlohmann::json& json) {
    if (const std::string type = json.at("type").get<std::string>(); type == "texture") loadSprite(json);
    else if (type == "spriteSheet") loadSpriteSheet(json);
}

void TextureAtlas::loadSprite(const nlohmann::json & json) {
    const auto sprite = json.get<Sprite>();
    const auto path = loadTexturePath(sprite);

    try {
        sf::Texture texture(path);
        atlas[sprite.texture] = std::move(texture);
    }
    catch (const sf::Exception& e) {
        std::error_code error;
        const auto absolutePath = std::filesystem::absolute(path, error);
        std::cerr << "Failed to load image\n" << "Provided path: " << path << '\n' << "Absolute path: " << (error ? path : absolutePath) << '\n' << "Reason: " << e.what() << '\n';
    }
}

void TextureAtlas::loadSpriteSheet(const nlohmann::json & json) {
    const auto sprite = json.get<SpriteSheetData>();
    const auto path = loadTexturePath(sprite);

    try {
        sf::Texture texture(path);
        atlas[sprite.texture] = std::move(texture);
        spriteSheets[sprite.texture] = sprite;
    }
    catch (const sf::Exception& e) {
        std::error_code error;
        const auto absolutePath = std::filesystem::absolute(path, error);
        std::cerr << "Failed to load image\n" << "Provided path: " << path << '\n' << "Absolute path: " << (error ? path : absolutePath) << '\n' << "Reason: " << e.what() << '\n';
    }
}

sf::Texture &TextureAtlas::getTexture(const std::string& path) {
    const auto it = atlas.find(path);
    if (it == atlas.end()) throw std::runtime_error("TextureAtlas: Texture not found: " + path);
    return it->second;
}

SpriteSheetData &TextureAtlas::getSheet(const std::string & path) {
    const auto it = spriteSheets.find(path);
    if (it == spriteSheets.end()) throw std::runtime_error("TextureAtlas: Sprite Sheet not found: " + path);
    return it->second;
}
