//
// Created by Aidan on 12/29/2026.
//

#pragma once
#include "SFML/Graphics/RenderStates.hpp"
#include "SFML/Graphics/Shader.hpp"
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

class ResourceManager;

inline std::vector<fs::path> getFragments() {
    std::vector<fs::path> fragments;
    for (const auto &entry : fs::recursive_directory_iterator("resources/shaders")) {
        if (entry.is_regular_file() && entry.path().extension() == ".frag") fragments.emplace_back(entry.path());
    }
    return fragments;
}

class ShaderManager {
public:
    explicit ShaderManager(ResourceManager &manager);
    sf::Shader& getShader(const std::string& id);
    sf::RenderStates crtShader(sf::Glsl::Vec2, float, float);
    sf::RenderStates playerMaskShader();

private:
    ResourceManager &manager;
    std::unordered_map<std::string, sf::Shader> shaders;
};
