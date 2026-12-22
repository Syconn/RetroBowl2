//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/Player.h"
#include "DebugInstance.h"
#include "DebugState.h"

struct Settings;

class PlayerDebug : public DebugInstance {
  public:
    explicit PlayerDebug(DebugManager &manager, DebugState &state, Settings &settings) : DebugInstance(manager, state, settings) {}
    void renderMenu() override;
    void renderComponents(sf::RenderTarget &target) override;
    void tick(float deltaTime) override;
    void start() override;
    void end() override;

  private:
    void speedTest();
    void speedTestRender(sf::RenderTarget &target) const;
    void speedTestTick(float deltaTime);
    void movementTest();
    void movementTestRender(sf::RenderTarget &target) const;
    void movementTestTick(float deltaTime);
    bool running = false;
    Player player;
};
