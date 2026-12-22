//
// Created by Aidan on 12/21/2026.
//

#pragma once
#include "../../util/Settings.h"
#include "DebugState.h"

class DebugManager;

class DebugInstance {
public:
    virtual ~DebugInstance() = default;
    explicit DebugInstance(DebugManager& manager, DebugState& state, Settings& settings): manager(manager), state(state), settings(settings) {}
    virtual void renderMenu() = 0;
    virtual void renderComponents(sf::RenderTarget& target) = 0;
    virtual void tick(float deltaTime) = 0;
    virtual void start() = 0;
    virtual void end() = 0;
protected:
    DebugManager& manager;
    DebugState& state;
    Settings& settings;
};