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

sf::RenderStates ShaderManager::playerMaskShader() {
    sf::Shader & shader = getShader("player_mask");
    shader.setUniform("helmet", sf::Glsl::Vec4(1.f / 255.f, 1.f / 255.f, 1.f / 255.f, 1.f));
    shader.setUniform("helmet_detail", sf::Glsl::Vec4(36.f / 255.f, 18.f / 255.f, 95.f / 255.f, 1.f));
    shader.setUniform("skin", sf::Glsl::Vec4(178.f / 255.f, 138.f / 255.f, 94.f / 255.f, 1.f));
    shader.setUniform("facemask", sf::Glsl::Vec4(158.f / 255.f, 158.f / 255.f, 158.f / 255.f, 1.f));
    shader.setUniform("jersey", sf::Glsl::Vec4(36.f / 255.f, 18.f / 255.f, 95.f / 255.f, 1.f));
    shader.setUniform("sleeve_stripe", sf::Glsl::Vec4(1.f / 255.f, 1.f / 255.f, 1.f / 255.f, 1.f));
    shader.setUniform("pants", sf::Glsl::Vec4(1.f, 1.f, 1.f, 1.f));
    shader.setUniform("pants_stripe", sf::Glsl::Vec4(36.f / 255.f, 18.f / 255.f, 95.f / 255.f, 1.f));
    shader.setUniform("pants_shade", sf::Glsl::Vec4(217.f / 255.f, 217.f / 255.f, 217.f / 255.f, 1.f));
    shader.setUniform("sock_upper", sf::Glsl::Vec4(1.f / 255.f, 1.f / 255.f, 1.f / 255.f, 1.f));
    shader.setUniform("sock_lower", sf::Glsl::Vec4(230.f / 255.f, 230.f / 255.f, 230.f / 255.f, 1.f));
    shader.setUniform("cleats", sf::Glsl::Vec4(0.f, 0.f, 0.f, 1.f));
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
