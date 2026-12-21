//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/Settings.h"

class DebugUI {
public:
    explicit DebugUI(Settings& settings): settings(settings) {}
    void renderDebug() const;
private:
    bool noDebug = false;
    Settings& settings;
};
