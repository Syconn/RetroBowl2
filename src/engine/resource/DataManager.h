//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace fs = std::filesystem;

enum class DataType {
    UNKNOWN,
    DATA,
    TEXTURE,
    SPRITE
};

NLOHMANN_JSON_SERIALIZE_ENUM(DataType, {
    {DataType::UNKNOWN, nullptr},
    {DataType::DATA, "data"},
    {DataType::TEXTURE, "texture"},
    {DataType::SPRITE, "sprite"}
})

inline DataType loadType(const nlohmann::json& data) {
    return data.value("type", DataType::UNKNOWN);
}

inline nlohmann::json loadJson(const fs::path &path) {
    std::ifstream file(path);

    if (!file.is_open()) throw std::runtime_error("Failed to open JSON file: " + path.string());

    try {
        nlohmann::json data;
        file >> data;
        return data;
    } catch (const nlohmann::json::parse_error& e) {
        std::cerr << "Failed parsing: " << path << '\n';
        std::cerr << e.what() << '\n';
        throw;
    }
}

inline std::vector<fs::path> getJsonFiles() {
    std::vector<fs::path> jsonFiles;
    for (const auto &entry : fs::recursive_directory_iterator("resources/data")) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") jsonFiles.emplace_back(entry.path());
    }
    return jsonFiles;
}

class ResourceManager;

class DataManager {
  public:
    explicit DataManager(ResourceManager &manager);
    void handleData(const nlohmann::json&) const;
    nlohmann::json getJson(const std::string& id);

  private:
    ResourceManager &manager;
    std::unordered_map<std::string, nlohmann::json> jsonFiles;
};
