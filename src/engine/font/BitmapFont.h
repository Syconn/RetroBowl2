#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <unordered_map>

class BitmapFont {
public:
    BitmapFont() = default;
    bool loadFromFile(const std::string& descriptorPath);
    void draw(sf::RenderTarget& target, const std::string& text, sf::Vector2f position, float scale = 1.f, sf::Color color = sf::Color::White) const;
    sf::Vector2f measure(const std::string& text, float scale = 1.f) const;
    bool isLoaded() const { return textureLoaded; }

private:
    struct Glyph {
        sf::IntRect rect;
        int xOffset = 0;
        int yOffset = 0;
        int xAdvance = 0;
    };

    sf::Texture atlas;
    std::unordered_map<unsigned int, Glyph> glyphs;
    int lineHeight = 10;
    bool textureLoaded = false;
};
