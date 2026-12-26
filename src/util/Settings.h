//
// Created by Aidan on 12/20/2026.
//

#pragma once

struct GameView {
    float xView = 650.f;
    float xViewMax = 1025.f;
    float xViewMin = 265.f;
};

struct DebugSettings {
    float speed = 10.f;
};

struct Preferences {
    float throwScalar = 2.f;
};

struct Settings {
    bool bulletPass{};
    GameView view;
    DebugSettings debug;
    Preferences preferences;
};
