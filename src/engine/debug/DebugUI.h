//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "PlayerDebug.h"
#include "../../gameplay/Settings.h"

enum class DebugState {
    NONE,
    PLAYER_SPEED_TEST,
};

inline constexpr const char* DEBUG_STATE_NAMES[] = {
    "None",
    "Player Speed Test"
};

class DebugUI {
public:
    explicit DebugUI(Settings& settings): settings(settings) {}
    void render();
    void tick(float deltaTime);
private:
    bool noDebug = false;
    Settings& settings;
    // PlayerDebug playerDebugger;
    DebugState debugState = DebugState::NONE;
};
