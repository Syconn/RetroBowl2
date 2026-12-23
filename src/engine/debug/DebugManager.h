//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "DebugState.h"
#include "PlayerDebug.h"
#include "QuaterbackDebug.h"

class GameEngine;

class DebugManager {
  public:
    explicit DebugManager(GameEngine& engine) : engine(engine) {
        instances.emplace_back(std::make_unique<PlayerDebug>(*this, engine));
        instances.emplace_back(std::make_unique<QuaterbackDebug>(*this, engine));
    }
    DebugState& currentState();
    void renderDebugMenu();
    void renderDebugComponents(sf::RenderTarget& target) const;
    void tick(float deltaTime) const;

  private:
    bool noDebug = false;
    GameEngine& engine;
    DebugState debugState = DebugState::NONE;
    std::vector<std::unique_ptr<DebugInstance>> instances;
};
