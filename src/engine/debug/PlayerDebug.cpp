//
// Created by Aidan on 12/20/2026.
//

#include "PlayerDebug.h"

void PlayerDebug::renderMenu() {

}

void PlayerDebug::renderComponents(sf::RenderTarget& target) {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            speedTestRender(target);
            break;
        default:
            break;
    }
}

void PlayerDebug::tick(const float deltaTime) {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            speedTestTick(deltaTime);
            break;
        default:
            break;
    }
}

void PlayerDebug::start() {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            speedTest();
            break;
        default:
            break;
    }
}

void PlayerDebug::end() {
    switch (state) {
        default: break;
    }
}

void PlayerDebug::speedTest() {
    player.setPosition({settings.view.xView, 150.f});
}

void PlayerDebug::speedTestRender(sf::RenderTarget& target) {
    player.render(target);
}

void PlayerDebug::speedTestTick(float deltaTime) {

}
