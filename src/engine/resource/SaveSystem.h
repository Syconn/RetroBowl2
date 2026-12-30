//
// Created by Aidan on 12/27/2026.
//

#pragma once
#include "../../util/Configuration.h"
#include "nlohmann/json.hpp"

#include <filesystem>

namespace fs = std::filesystem;

inline nlohmann::json preferenceToJson(const Preferences& p) {
    return  {
        {"throwScalar", p.throwScalar},
        {"crtEffect", p.crtEffect},
        {"crtStrength", p.crtStrength}
    };
}

inline Preferences jsonToPreference(const nlohmann::json & json) {
    return {
        false,
        json.value("throwScalar", 2.f),
        json.value("crtStrength", 1.f),
        json.value("crtEffect", false)
    };
}

inline fs::path getSaveDirectory() {
    const char* appData = std::getenv("LOCALAPPDATA");

    if (!appData) throw std::runtime_error("LOCALAPPDATA not found");
    fs::path path = fs::path(appData) / "RetroBowl2";
    fs::create_directories(path);

    return path;
}

class SaveSystem {
public:
    explicit SaveSystem(Preferences& preferences): preferences(preferences) {
        loadPreference();
    }
    void tick() const;

private:
    void loadPreference() const;

    Preferences& preferences;
};
