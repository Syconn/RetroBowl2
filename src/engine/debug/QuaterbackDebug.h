//
// Created by Aidan on 12/22/2026.
//

#pragma once
#include "../../gameplay/Player.h"
#include "DebugInstance.h"

struct Settings;

class QuaterbackDebug : public DebugInstance {
public:
    explicit QuaterbackDebug(DebugManager &manager, GameEngine &engine) : DebugInstance(manager, engine) {}
    void renderMenu() override;
    void renderComponents(sf::RenderTarget &target) override;
    void tick(float deltaTime) override;
    void start() override;
    void end() override;
private:
    void throwTest();
    void throwTestRender(sf::RenderTarget &target) const;
    void throwTestTick(float deltaTime);

    Player player;
};
