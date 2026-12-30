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

sf::RenderStates ShaderManager::crtShader(const sf::Glsl::Vec2 resolution, const float elapsedTime, const float intensity) {
    sf::Shader & shader = getShader("crt");
    shader.setUniform("resolution", resolution);
    shader.setUniform("time", elapsedTime);
    shader.setUniform("intensity", intensity);
    sf::RenderStates states;
    states.shader = &shader;
    return states;
}

sf::Shader &ShaderManager::getShader(const std::string &id) {
    const auto path = "resources/shaders/" + id + ".frag";
    const auto it = shaders.find(path);
    if (it == shaders.end()) throw std::runtime_error("Shader Manager: Shader not found: " + path);
    return it->second;
}
