//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/Settings.h"
#include "DebugState.h"
#include "PlayerDebug.h"

class DebugManager {
  public:
    explicit DebugManager(Settings &settings) : settings(settings) {
        instances.emplace_back(std::make_unique<PlayerDebug>(debugState, settings));
    }
    void renderDebugMenu();
    void renderDebugComponents(sf::RenderTarget& target) const;
    void tick(float deltaTime) const;

  private:
    bool noDebug = false;
    Settings &settings;
    DebugState debugState = DebugState::NONE;
    std::vector<std::unique_ptr<DebugInstance>> instances;
};
