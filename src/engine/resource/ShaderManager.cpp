//
// Created by Aidan on 12/29/2026.
//

#include "ShaderManager.h"

#include "ResourceManager.h"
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

sf::RenderStates ShaderManager::playerMaskShader(const PlayerUniform& uniform) {
    const auto [teams] = manager.getData().getJson("uniforms").get<UniformConfig>();
    const auto it = teams.find(uniform.team);
    if (it == teams.end()) throw std::runtime_error("Team not found: " + uniform.team);
    const auto& team = it->second;
    const auto& [colors] = team.get(uniform.type);

    sf::Shader & shader = getShader("player_mask");
    shader.setUniform("helmet", hexToVec4(colors.helmet));
    shader.setUniform("helmet_detail", hexToVec4(colors.helmet_detail));
    shader.setUniform("skin", hexToVec4(colors.skin));
    shader.setUniform("facemask", hexToVec4(colors.facemask));
    shader.setUniform("jersey", hexToVec4(colors.jersey));
    shader.setUniform("sleeve_stripe", hexToVec4(colors.sleeve_stripe));
    shader.setUniform("pants", hexToVec4(colors.pants));
    shader.setUniform("pants_stripe", hexToVec4(colors.pants_stripe));
    shader.setUniform("pants_shade", hexToVec4(colors.pants_shade));
    shader.setUniform("sock_upper", hexToVec4(colors.sock_upper));
    shader.setUniform("sock_lower", hexToVec4(colors.sock_lower));
    shader.setUniform("cleats", hexToVec4(colors.cleats));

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
