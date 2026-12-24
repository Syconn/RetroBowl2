//
// Created by Aidan on 12/22/2026.
//

#pragma once
#include "../../gameplay/entities/Football.h"
#include "../../gameplay/entities/Player.h"
#include "../../gameplay/entities/ThrowPath.h"
#include "DebugInstance.h"

struct Settings;

template<typename T> std::string writeVector(sf::Vector2<T> vector2) {
    return std::to_string(vector2.x) + "X " + std::to_string(vector2.y) + "Y";
}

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
    void throwTestRender(sf::RenderTarget &renderTarget) const;
    void throwTestTick(float deltaTime);

    Player player;
    Football football;
    ThrowPath throwPath;
};
