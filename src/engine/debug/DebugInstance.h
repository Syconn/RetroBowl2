//
// Created by Aidan on 12/21/2026.
//

#pragma once
#include "../../gameplay/Settings.h"
#include "DebugState.h"

class DebugInstance {
public:
    virtual ~DebugInstance() = default;
    explicit DebugInstance(DebugState& state, Settings& settings): state(state), settings(settings) {}
    virtual void renderMenu() = 0;
    virtual void renderComponents(sf::RenderTarget& target) = 0;
    virtual void tick(float deltaTime) = 0;
    virtual void start() = 0;
    virtual void end() = 0;
protected:
    DebugState &state;
    Settings &settings;
};