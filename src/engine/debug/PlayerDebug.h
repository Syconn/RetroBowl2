//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "../../gameplay/Player.h"

// 20 yds = 200px, Max: QB 5.7s, TE 5.4s, RB 5.1s, DB 5.1s,  
class PlayerDebug
{
public:
    PlayerDebug();
    void playerSpeedTest();
    void render();
    void tick(float deltaTime);
private:
    Player player;
};
