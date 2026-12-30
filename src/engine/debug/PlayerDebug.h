//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/entities/Player.h"
#include "DebugInstance.h"

struct Configuration;

class PlayerDebug : public DebugInstance {
  public:
    explicit PlayerDebug(DebugManager &manager, GameEngine &engine);
    void renderMenu() override;
    void renderComponents(sf::RenderTarget &target) override;
    void tick(float deltaTime) override;
    void start() override;
    void end() override;

  private:
    void speedTest() const;
    void speedTestRender(sf::RenderTarget &target);
    void speedTestTick(float deltaTime);
    void movementTest();
    void movementTestRender(sf::RenderTarget &target);
    void movementTestTick(float deltaTime) const;
    bool running = false;
    Player player;
};
