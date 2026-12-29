//
// Created by Aidan on 12/20/2026.
//

#pragma once

#include "InputHandler.h"

#include "../gameplay/GameManager.h"
#include "../util/Configuration.h"
#include "RenderEngine.h"
#include "debug/DebugManager.h"
#include "resource/ResourceManager.h"

class GameEngine {
  public:
    explicit GameEngine(): resourceManager(preferences), renderer(*this), debugger(*this), gameManager(configuration), inputHandler(*this) {}

    void run();
    void render(sf::RenderTarget& target);

    GameManager& getManager();
    Preferences& getPreferences();
    Debug& getDebug();
    Configuration& getConfiguration();
    InputHandler& getInputHandler();
    RenderEngine& getRenderer();
    ResourceManager& getResources();

  private:
    void processEvents();
    void tick(float deltaTime);

    //Config
    Preferences preferences;
    Debug debug;
    Configuration configuration;

    ResourceManager resourceManager;
    RenderEngine renderer;
    DebugManager debugger;
    GameManager gameManager;
    InputHandler inputHandler;
};
