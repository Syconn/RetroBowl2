//
// Created by Aidan on 12/29/2026.
//

#include "ShaderManager.h"
#include "SFML/Graphics/Shader.hpp"

ShaderManager::ShaderManager(ResourceManager &manager): manager(manager) {
    const auto files = getFragments();
    for (const auto &f : files) {
        if (sf::Shader shader; shader.loadFromFile(f, sf::Shader::Type::Fragment)) shaders.emplace(f.generic_string(), std::move(shader));
    }
}

void ShaderManager::crtShader() {

}

sf::Shader &ShaderManager::getShader(const std::string &id) {
    return shaders.at("resources/shaders/" + id + ".frag");
}
