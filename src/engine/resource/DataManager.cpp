//
// Created by Aidan on 12/25/2026.
//

#include "DataManager.h"
#include "ResourceManager.h"

DataManager::DataManager(ResourceManager &manager) : manager(manager) {
    const auto files = getJsonFiles("resources/data");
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
        case DataType::SPRITE_SHEET:
            manager.getAtlas().loadTexture(json);
            break;
        default: break;
    }
}

nlohmann::json DataManager::getJson(const std::string &id) {
    return jsonFiles.at("resources/data/" + id + ".json");
}
