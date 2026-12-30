//
// Created by Aidan on 12/20/2026.
//

#include "PlayerDebug.h"
#include "../../util/ImGuiHelper.h"
#include "DebugManager.h"
#include "../GameEngine.h"

PlayerDebug::PlayerDebug(DebugManager &manager, GameEngine &engine) : DebugInstance(manager, engine), player(engine.getResources().getShaders(), engine.getResources().getAtlas()) {}

void PlayerDebug::renderMenu() {
    switch (manager.currentState()) {
        case DebugState::PLAYER_SPEED_TEST:
            if (ImGui::Button("Start Test")) speedTest();
            ImGui::InputFloat("Speed", &engine.getDebug().speed, 0.5f, 5.f, "%.1f");
            break;
        case DebugState::PLAYER_MOVEMENT_TEST:
            if (ImGui::Button("Start Test")) movementTest();
            StarRating("Speed Rating", player.getAttributes().speed);
            EnumDropdown("Player Position", player.getAttributes().position, POSITION_NAMES, IM_ARRAYSIZE(POSITION_NAMES));
            KeybindButton("Move Up", engine.getInputHandler().getBindings().jukeUp);
            KeybindButton("Move Down", engine.getInputHandler().getBindings().jukeDown);
            break;
        default: break;
    }
}

void PlayerDebug::renderComponents(sf::RenderTarget& target) {
    switch (manager.currentState()) {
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
    switch (manager.currentState()) {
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

}

void PlayerDebug::end() {
    switch (manager.currentState()) {
        case DebugState::PLAYER_MOVEMENT_TEST:
            running = false;
            engine.getManager().endTimer();
            break;
        default: break;
    }
}

void PlayerDebug::speedTest() {
    player.setPosition({650.f, 150.f});
    engine.getManager().startTimer();
    engine.getConfiguration().xView = 650.f;
}

void PlayerDebug::speedTestRender(sf::RenderTarget& target) {
    player.render(target);
}

void PlayerDebug::speedTestTick(const float deltaTime) { // Lol its 211 / time
    if (const auto pos = player.getPosition(); pos.x <= 650.f - 200.f - 11.f) engine.getManager().endTimer();
    else player.setPosition({pos.x - engine.getDebug().speed * deltaTime, pos.y});
}

void PlayerDebug::movementTest() {
    player.setPosition({1150.f, 150.f});
    engine.getConfiguration().xView = 1150.f;
    running = true;
    engine.getManager().startTimer();
}

void PlayerDebug::movementTestRender(sf::RenderTarget &target) {
    player.render(target);
}

void PlayerDebug::movementTestTick(const float deltaTime) {
    if (!running) return;

    auto updatePosition = player.getPosition();
    updatePosition -= {player.getPlayerSpeed() * deltaTime, 0.f};

    if (engine.getInputHandler().userJukedUp()) updatePosition.y -= PLAYER_JUKE;
    if (engine.getInputHandler().userJukedDown()) updatePosition.y += PLAYER_JUKE;

    if (updatePosition.x < 139 || updatePosition.x > 1150 || updatePosition.y > 218 || updatePosition.y < 65) {
        engine.getManager().endTimer();
        return;
    }

    player.setPosition(updatePosition);
    engine.getConfiguration().xView = updatePosition.x;
}
