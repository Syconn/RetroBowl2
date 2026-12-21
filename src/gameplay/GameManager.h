//
// Created by Aidan on 12/21/2026.
//

#ifndef RETROBOWL2_GAMEMANAGER_H
#define RETROBOWL2_GAMEMANAGER_H
#include "SFML/Graphics/RenderWindow.hpp"

class GameManager {
  public:
    void startTimer();
    void endTimer();
    void displayTimer(sf::RenderTarget &window);

  private:
    int quarter = 1;
    int gameClock = 2;
    float time = 0;
};

#endif // RETROBOWL2_GAMEMANAGER_H
