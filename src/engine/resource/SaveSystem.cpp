//
// Created by Aidan on 12/27/2026.
//

#include "SaveSystem.h"
#include <fstream>

void SaveSystem::tick() const {
    if (preferences.dirty) {
        const auto json = preferenceToJson(preferences);
        if (std::ofstream file(getSaveDirectory() / "preferences.json"); file.is_open()) {
            file << json.dump(4);
            preferences.dirty = false;
        }
    }
}

void SaveSystem::loadPreference() const {
    if (std::ifstream file(getSaveDirectory() / "preferences.json"); file.is_open()) {
        nlohmann::json json;
        file >> json;
        preferences = jsonToPreference(json);
    }
}
