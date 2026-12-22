//
// Created by Aidan on 12/20/2026.
//

#include "PlayerDebug.h"
#include "../../util/ImGuiHelper.h"
#include "DebugManager.h"

#include <iostream>

void PlayerDebug::renderMenu() {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            if (ImGui::Button("Start Test")) speedTest();
            ImGui::InputFloat("Speed", &settings.speed, 0.5f, 5.f, "%.1f");
            break;
        case DebugState::PLAYER_MOVEMENT_TEST:
            if (ImGui::Button("Start Test")) movementTest();
            StarRating("Speed Rating", player.getAttributes().speed);
            EnumDropdown("Player Position", player.getAttributes().position, POSITION_NAMES, IM_ARRAYSIZE(POSITION_NAMES));
            break;
        default: break;
    }
}

void PlayerDebug::renderComponents(sf::RenderTarget& target) {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            speedTestRender(target);
            break;
        case DebugState::PLAYER_MOVEMENT_TEST:
            movementTestRender(target);
            break;
        default: break;
    }
}

void PlayerDebug::tick(const float deltaTime) {
    switch (state) {
        case DebugState::PLAYER_SPEED_TEST:
            speedTestTick(deltaTime);
            break;
        case DebugState::PLAYER_MOVEMENT_TEST:
            movementTestTick(deltaTime);
            break;
        default: break;
    }
}

void PlayerDebug::start() {
    switch (state) {
        default: break;
    }
}

void PlayerDebug::end() {
    switch (state) {
        case DebugState::PLAYER_MOVEMENT_TEST:
            running = false;
            break;
        default: break;
    }
}

void PlayerDebug::speedTest() {
    player.setPosition({650.f, 150.f});
    manager.gameManager.startTimer();
}

void PlayerDebug::speedTestRender(sf::RenderTarget& target) const {
    player.render(target);
}

void PlayerDebug::speedTestTick(const float deltaTime) { // Lol its 211 / time
    if (const auto pos = player.getPosition(); pos.x <= 650.f - 200.f - 11.f) manager.gameManager.endTimer();
    else player.setPosition({pos.x - settings.speed * deltaTime, pos.y});
}

void PlayerDebug::movementTest() {
    player.setPosition({1150.f, 150.f});
    settings.view.xView = 1150.f;
    running = true;
    manager.gameManager.startTimer();
}

void PlayerDebug::movementTestRender(sf::RenderTarget &target) const {
    player.render(target);
}

void PlayerDebug::movementTestTick(const float deltaTime) { // TODO Add Movement Controls
    if (!running) return;

    auto updatePosition = player.getPosition();
    updatePosition -= {player.getPlayerSpeed() * deltaTime, 0.f};

    if (updatePosition.x < 139 || updatePosition.x > 1150 || updatePosition.y > 218 || updatePosition.y < 65) {
        manager.gameManager.endTimer();
        return;
    }
    player.setPosition(updatePosition);
    settings.view.xView = updatePosition.x;
}
