//
// Created by Aidan on 12/20/2026.
//

#pragma once

struct Debug {
    float speed = 10.f;
};

struct Preferences {
    bool dirty = false;
    float throwScalar = 2.f;
    float crtStrength = 1.f;
    bool crtEffect = false;
};

struct Configuration {
    float yView = 150.f;
    float yViewMax = 154.f;
    float yViewMin = 106.f;
    float xView = 650.f;
    float xViewMax = 1025.f;
    float xViewMin = 265.f;
    bool bulletPass = false;
};
