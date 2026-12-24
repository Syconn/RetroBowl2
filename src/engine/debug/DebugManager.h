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

        for (const auto & instance : instances) instance->start();
    }
    DebugState& currentState();
    void renderDebugMenu();
    void renderDebugComponents(sf::RenderTarget& target) const;
    void tick(float deltaTime) const;

  private:
    bool noDebug = false;
    GameEngine& engine;
    DebugState debugState = DebugState::THROWING_TEST;
    std::vector<std::unique_ptr<DebugInstance>> instances;
};
