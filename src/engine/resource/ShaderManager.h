//
// Created by Aidan on 12/29/2026.
//

#pragma once
#include "../../util/PlayerUniform.h"
#include "SFML/Graphics/RenderStates.hpp"
#include "SFML/Graphics/Shader.hpp"
#include "nlohmann/json.hpp"

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

using json = nlohmann::json;

struct UniformColors {
    std::string helmet;
    std::string helmet_detail;
    std::string skin;
    std::string facemask;
    std::string jersey;
    std::string sleeve_stripe;
    std::string pants;
    std::string pants_stripe;
    std::string pants_shade;
    std::string sock_upper;
    std::string sock_lower;
    std::string cleats;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(UniformColors, helmet,  helmet_detail, skin, facemask, jersey, sleeve_stripe, pants, pants_stripe, pants_shade, sock_upper, sock_lower, cleats)
};

struct Uniform {
    UniformColors colors;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Uniform, colors)
};

struct TeamUniforms {
    Uniform home;
    Uniform away;
    Uniform alt;
    Uniform rush;

    [[nodiscard]] const Uniform& get(const std::string& type) const {
        if (type == "home") return home;
        if (type == "away") return away;
        if (type == "alt") return alt;
        if (type == "rush") return rush;

        throw std::runtime_error("Invalid uniform type: " + type);
    }

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(TeamUniforms, home, away, alt, rush)
};

struct UniformConfig {
    std::unordered_map<std::string, TeamUniforms> teams;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(UniformConfig, teams)
};

class ResourceManager;

inline std::vector<fs::path> getFragments() {
    std::vector<fs::path> fragments;
    for (const auto &entry : fs::recursive_directory_iterator("resources/shaders")) {
        if (entry.is_regular_file() && entry.path().extension() == ".frag") fragments.emplace_back(entry.path());
    }
    return fragments;
}

inline sf::Glsl::Vec4 hexToVec4(const std::string& hex) {
    if (hex.size() != 7 || hex[0] != '#') throw std::invalid_argument("Invalid hex color: " + hex);
    const unsigned int rgb = std::stoul(hex.substr(1), nullptr, 16);
    return {static_cast<float>((rgb >> 16) & 0xFF) / 255.f, static_cast<float>((rgb >> 8) & 0xFF) / 255.f, static_cast<float>(rgb & 0xFF) / 255.f, 1.f};
}

class ShaderManager {
public:
    explicit ShaderManager(ResourceManager &manager);
    sf::Shader& getShader(const std::string& id);
    sf::RenderStates crtShader(sf::Glsl::Vec2, float, float);
    sf::RenderStates playerMaskShader(const PlayerUniform& uniform);
    sf::RenderStates fieldMaskShader(const PlayerUniform&, const PlayerUniform&);

private:
    ResourceManager &manager;
    std::unordered_map<std::string, sf::Shader> shaders;
};
