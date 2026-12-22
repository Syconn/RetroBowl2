/*
 * Provided by Chatgpt for fnt fonts
 */

#include "BitmapFont.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>

namespace {
int getInt(const std::string &line, const std::string &key, int fallback = 0) {
    const std::string needle = key + "=";
    const auto start = line.find(needle);
    if (start == std::string::npos) return fallback;

    const auto valueStart = start + needle.size();
    const auto valueEnd = line.find_first_of(" \t\r\n", valueStart);

    try {
        return std::stoi(line.substr(valueStart, valueEnd - valueStart));
    } catch (...) { return fallback; }
}

std::string getString(const std::string &line, const std::string &key) {
    const std::string needle = key + "=\"";
    const auto start = line.find(needle);
    if (start == std::string::npos) return {};

    const auto valueStart = start + needle.size();
    const auto valueEnd = line.find('"', valueStart);
    if (valueEnd == std::string::npos) return {};

    return line.substr(valueStart, valueEnd - valueStart);
}
} // namespace

bool BitmapFont::loadFromFile(const std::string &descriptorPath) {
    glyphs.clear();
    textureLoaded = false;

    std::ifstream file(descriptorPath);
    if (!file.is_open()) return false;

    const std::filesystem::path descriptor = descriptorPath;
    const auto descriptorDirectory = descriptor.parent_path();

    std::string atlasFilename;
    std::string line;

    while (std::getline(file, line)) {
        if (line.rfind("common ", 0) == 0) {
            lineHeight = getInt(line, "lineHeight", lineHeight);
        } else if (line.rfind("page ", 0) == 0) {
            atlasFilename = getString(line, "file");
        } else if (line.rfind("char ", 0) == 0) {
            const auto id = static_cast<unsigned int>(getInt(line, "id"));

            Glyph glyph;
            glyph.rect = sf::IntRect({getInt(line, "x"), getInt(line, "y")}, {getInt(line, "width"), getInt(line, "height")});
            glyph.xOffset = getInt(line, "xoffset");
            glyph.yOffset = getInt(line, "yoffset");
            glyph.xAdvance = getInt(line, "xadvance", glyph.rect.size.x);

            glyphs[id] = glyph;
        }
    }

    if (atlasFilename.empty()) return false;

    textureLoaded = atlas.loadFromFile((descriptorDirectory / atlasFilename).string());
    if (textureLoaded) atlas.setSmooth(false);

    return textureLoaded && !glyphs.empty();
}

void BitmapFont::draw(sf::RenderTarget &target, const std::string &text, sf::Vector2f position, float scale, sf::Color color) const {
    if (!textureLoaded || scale <= 0.f) return;

    sf::VertexArray vertices(sf::PrimitiveType::Triangles);
    float cursorX = position.x;
    float cursorY = position.y;

    for (unsigned char character : text) {
        if (character == '\n') {
            cursorX = position.x;
            cursorY += static_cast<float>(lineHeight) * scale;
            continue;
        }

        if (character == '\t') {
            cursorX += static_cast<float>(lineHeight * 2) * scale;
            continue;
        }

        auto found = glyphs.find(character);
        if (found == glyphs.end()) {
            found = glyphs.find(static_cast<unsigned int>('?'));
            if (found == glyphs.end()) continue;
        }

        const Glyph &glyph = found->second;
        const float x = cursorX + static_cast<float>(glyph.xOffset) * scale;
        const float y = cursorY + static_cast<float>(glyph.yOffset) * scale;
        const float width = static_cast<float>(glyph.rect.size.x) * scale;
        const float height = static_cast<float>(glyph.rect.size.y) * scale;

        if (glyph.rect.size.x > 0 && glyph.rect.size.y > 0) {
            const sf::Vector2f topLeft{x, y};
            const sf::Vector2f topRight{x + width, y};
            const sf::Vector2f bottomRight{x + width, y + height};
            const sf::Vector2f bottomLeft{x, y + height};

            const float texX = static_cast<float>(glyph.rect.position.x);
            const float texY = static_cast<float>(glyph.rect.position.y);
            const float texRight = texX + static_cast<float>(glyph.rect.size.x);
            const float texBottom = texY + static_cast<float>(glyph.rect.size.y);

            const sf::Vector2f uvTopLeft{texX, texY};
            const sf::Vector2f uvTopRight{texRight, texY};
            const sf::Vector2f uvBottomRight{texRight, texBottom};
            const sf::Vector2f uvBottomLeft{texX, texBottom};

            // Triangle 1
            // SFML 3: assign Vertex fields explicitly.
            sf::Vertex v0;
            v0.position = topLeft;
            v0.color = color;
            v0.texCoords = uvTopLeft;

            sf::Vertex v1;
            v1.position = topRight;
            v1.color = color;
            v1.texCoords = uvTopRight;

            sf::Vertex v2;
            v2.position = bottomRight;
            v2.color = color;
            v2.texCoords = uvBottomRight;

            sf::Vertex v3;
            v3.position = bottomLeft;
            v3.color = color;
            v3.texCoords = uvBottomLeft;

            // Triangle 1
            vertices.append(v0);
            vertices.append(v1);
            vertices.append(v2);

            // Triangle 2
            vertices.append(v0);
            vertices.append(v2);
            vertices.append(v3);
        }

        // Spaces and other zero-area glyphs still advance the text cursor.
        cursorX += static_cast<float>(glyph.xAdvance) * scale;
    }

    if (vertices.getVertexCount() == 0) return;

    sf::RenderStates states;
    states.texture = &atlas;
    target.draw(vertices, states);
}

sf::Vector2f BitmapFont::measure(const std::string &text, float scale) const {
    float currentLineWidth = 0.f;
    float widestLine = 0.f;
    int lineCount = 1;

    for (unsigned char character : text) {
        if (character == '\n') {
            widestLine = std::max(widestLine, currentLineWidth);
            currentLineWidth = 0.f;
            ++lineCount;
            continue;
        }

        if (character == '\t') {
            currentLineWidth += static_cast<float>(lineHeight * 2);
            continue;
        }

        auto found = glyphs.find(character);
        if (found == glyphs.end()) found = glyphs.find(static_cast<unsigned int>('?'));

        if (found != glyphs.end()) currentLineWidth += static_cast<float>(found->second.xAdvance);
    }

    widestLine = std::max(widestLine, currentLineWidth);

    return {widestLine * scale, static_cast<float>(lineCount * lineHeight) * scale};
}
