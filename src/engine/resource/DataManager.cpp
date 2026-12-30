//
// Created by Aidan on 12/25/2026.
//

#include "DataManager.h"
#include "ResourceManager.h"

namespace fs = std::filesystem;

DataManager::DataManager(ResourceManager &manager) : manager(manager) {
    const auto files = getJsonFiles();
    for (const auto &f : files) {
        const auto json = loadJson(f);
        jsonFiles[f.generic_string()] = json;
        handleData(json);
    }
}

void DataManager::handleData(const nlohmann::json& json) const {
    switch (loadType(json)) {
        case DataType::TEXTURE:
        case DataType::SPRITE:
            manager.getAtlas().load(json);
            break;
        default: break;
    }
}

nlohmann::json DataManager::getJson(const std::string &id) {
    const auto path = "resources/data/" + id + ".json";
    const auto it = jsonFiles.find(path);
    if (it == jsonFiles.end()) throw std::runtime_error("Data Manager: Json not found: " + path);
    return it->second;
}
