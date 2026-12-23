//
// Created by Aidan on 12/21/2026.
//

#pragma once

enum class DebugState {
    NONE,
    PLAYER_SPEED_TEST,
    PLAYER_MOVEMENT_TEST,
    THROWING_TEST
};

inline constexpr const char* DEBUG_STATE_NAMES[] = {
    "None",
    "Player Speed Test",
    "Player Movement Test",
    "Quaterback Throwing Test"
};