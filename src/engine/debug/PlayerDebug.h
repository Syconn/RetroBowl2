//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/entities/Player.h"
#include "DebugInstance.h"

struct Settings;

class PlayerDebug : public DebugInstance {
  public:
    explicit PlayerDebug(DebugManager &manager, GameEngine &engine) : DebugInstance(manager, engine) {}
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
