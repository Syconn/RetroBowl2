//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/Player.h"
#include "DebugInstance.h"
#include "DebugState.h"

struct Settings;
// 20 yds = 200px, Max: QB 5.7s, TE 5.4s, RB 5.1s, DB 5.1s,
// player.setPosition({settings.view.xView, 150.f});
class PlayerDebug: public DebugInstance {
  public:
    explicit PlayerDebug(DebugState &state, Settings &settings) : DebugInstance(state, settings) {}

  private:
    void renderMenu() override;
    void renderComponents(sf::RenderTarget& target) override;
    void tick(float deltaTime) override;
    void start() override;
    void end() override;
    void speedTest();
    void speedTestRender(sf::RenderTarget& target);
    void speedTestTick(float deltaTime);
    Player player;
};
