//
// Created by Aidan on 12/30/2026.
//

#pragma once
#include "../engine/resource/DataManager.h"

#include <random>
#include <string>
#include <utility>

struct Teams {
    std::vector<std::string> teams;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Teams, teams)
};

struct UniformType {
    std::vector<std::string> uniform_type;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(UniformType, uniform_type)
};

struct PlayerUniform {
    PlayerUniform(DataManager& manager, std::string team, std::string type) : manager(manager), team(std::move(team)), type(std::move(type)) {}
    explicit PlayerUniform(DataManager& manager): manager(manager) {}

    void randomTeam() {
        static std::mt19937 rng(std::random_device{}());

        const auto& teams = manager.getJson("teams").get<Teams>().teams;
        const auto& types = manager.getJson("uniform_types").get<UniformType>().uniform_type;

        std::uniform_int_distribution<size_t> teamDist(0, teams.size() - 1);
        std::uniform_int_distribution<size_t> typeDist(0, types.size() - 1);

        team = teams[teamDist(rng)];
        type = types[typeDist(rng)];
    }

    DataManager& manager;
    std::string team;
    std::string type;
};