//
// Created by Aidan on 12/21/2026.
//

#pragma once

#include "../engine/font/BitmapFont.h"
#include "../hud/GameHUD.h"
#include "../util/Configuration.h"

inline std::string getTimerStr(const float time) {
    const int totalSeconds = static_cast<int>(time);
    const int minutes = totalSeconds / 60;
    const int seconds = totalSeconds % 60;
    const int tenths = static_cast<int>(time * 10) % 10;

    std::ostringstream clock;
    clock << minutes << ":" << std::setw(2) << std::setfill('0') << seconds << "." << tenths;
    return clock.str();
}

class GameManager {
  public:
    explicit GameManager(Configuration &settings);
    void startTimer();
    void endTimer();
    void tick(float deltaTime);
    void renderWindow(sf::RenderWindow &window);
    void setDebugText(const std::string &text);
    void resetDebugText();
    std::string leftText();
    std::string centerText() const;

  private:
    int quarter = 1;
    int gameClock = 2;
    float time = 0.f;
    bool timerRunning = false;

    BitmapFont font;
    GameHUD hud;
    std::string debugText;
    Configuration &settings;
};