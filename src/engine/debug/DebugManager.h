//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/GameManager.h"
#include "../../util/Settings.h"
#include "DebugState.h"
#include "PlayerDebug.h"

class DebugManager {
  public:
    explicit DebugManager(GameManager& gameManager, Settings &settings) : gameManager(gameManager), settings(settings) {
        instances.emplace_back(std::make_unique<PlayerDebug>(*this, debugState, settings));
    }
    void renderDebugMenu();
    void renderDebugComponents(sf::RenderTarget& target) const;
    void tick(float deltaTime) const;

    GameManager& gameManager;

  private:
    bool noDebug = false;
    Settings &settings;
    DebugState debugState = DebugState::NONE;
    std::vector<std::unique_ptr<DebugInstance>> instances;
};
