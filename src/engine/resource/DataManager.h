//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace fs = std::filesystem;
using json = nlohmann::json;

inline json loadJson(const fs::path &path) {
    std::ifstream file(path);

    if (!file.is_open()) throw std::runtime_error("Failed to open JSON file: " + path.string());
    if (!file.is_open()) throw std::runtime_error("Failed to open JSON file: " + path.string());

    try {
        json data;
        file >> data;
        return data;
    } catch (const json::parse_error& e) {
        std::cerr << "Failed parsing: " << path << '\n';
        std::cerr << e.what() << '\n';
        throw;
    }
}

inline std::vector<fs::path> getJsonFiles(const fs::path &dir) {
    std::vector<fs::path> jsonFiles;
    for (const auto &entry : fs::recursive_directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") jsonFiles.emplace_back(entry.path());
    }
    return jsonFiles;
}

struct Data {
    std::string type;
    std::optional<std::string> texture;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Data, type, texture)


// json data = dataManager.getJson("sprites/football"); TODO look here
// SpriteSheetData spriteData = data.get<SpriteSheetData>();

class ResourceManager;

class DataManager {
  public:
    explicit DataManager(ResourceManager &manager) : manager(manager) {
        const auto files = getJsonFiles("resources/data");
        for (const auto &f : files) jsonFiles[f.generic_string()] = loadJson(f);
    }
    json getJson(const std::string& id) {
        return jsonFiles.at("resources/data/" + id + ".json");
    }

  private:
    ResourceManager &manager;
    std::unordered_map<std::string, json> jsonFiles;
};
