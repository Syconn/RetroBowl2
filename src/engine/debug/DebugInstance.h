//
// Created by Aidan on 12/21/2026.
//

#pragma once

class DebugManager;
class GameEngine;

class DebugInstance {
public:
    virtual ~DebugInstance() = default;
    explicit DebugInstance(DebugManager& manager, GameEngine& engine): manager(manager), engine(engine) {}
    virtual void renderMenu() = 0;
    virtual void renderComponents(sf::RenderTarget& target) = 0;
    virtual void tick(float deltaTime) = 0;
    virtual void start() = 0;
    virtual void end() = 0;
protected:
    DebugManager& manager;
    GameEngine& engine;
};