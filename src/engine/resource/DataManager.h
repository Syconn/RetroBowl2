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
    Unknown = 0, TEXTURE, SPRITE, SPRITE_SHEET
};

NLOHMANN_JSON_SERIALIZE_ENUM(DataType, {
    {DataType::Unknown, nullptr},
    {DataType::TEXTURE, "texture"},
    {DataType::SPRITE, "sprite"},
    {DataType::SPRITE_SHEET, "sprite_sheet"}
})

constexpr DataType loadType(const nlohmann::json& data) {
    return data.value("type", DataType::Unknown);
}

inline nlohmann::json loadJson(const fs::path &path) {
    std::ifstream file(path);

    if (!file.is_open()) throw std::runtime_error("Failed to open JSON file: " + path.string());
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

inline std::vector<fs::path> getJsonFiles(const fs::path &dir) {
    std::vector<fs::path> jsonFiles;
    for (const auto &entry : fs::recursive_directory_iterator(dir)) {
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
