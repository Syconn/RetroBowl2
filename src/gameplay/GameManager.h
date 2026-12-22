//
// Created by Aidan on 12/21/2026.
//

#pragma once

#include "../engine/font/BitmapFont.h"
#include "../hud/GameHUD.h"
#include "Settings.h"

class GameManager {
  public:
    explicit GameManager(Settings& settings);
    void startTimer();
    void endTimer();
    void tick(float deltaTime);
    void render(sf::RenderWindow& window);

  private:
    int quarter = 1;
    int gameClock = 2;
    float time = 0.f;
    bool timerRunning = false;

    BitmapFont font;
    GameHUD hud;
    Settings& settings;
};