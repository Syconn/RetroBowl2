//
// Created by Aidan on 12/22/2026.
//

#include "QuaterbackDebug.h"
#include "DebugManager.h"
#include "../GameEngine.h"

#include <imgui.h>

QuaterbackDebug::QuaterbackDebug(DebugManager &manager, GameEngine &engine) : DebugInstance(manager, engine) {
    target.setRadius(1.f);
    target.setFillColor(sf::Color::White);
}

void QuaterbackDebug::renderMenu() {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            ImGui::InputFloat("Throw Drag Scalar", &engine.getSettings().throwScalar, 0.5f, 1.f, "%.1f");
            ImGui::Checkbox("Bullet Pass", &engine.getSettings().debug.bulletPass);
            break;
        default: break;
    }
}

void QuaterbackDebug::renderComponents(sf::RenderTarget &renderTarget) {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            throwTestRender(renderTarget);
            break;
        default: break;
    }
}

void QuaterbackDebug::tick(const float deltaTime) {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            throwTestTick(deltaTime);
            break;
        default: break;
    }
}

void QuaterbackDebug::start() {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            throwTest();
            break;
        default: break;
    }
}

void QuaterbackDebug::end() {
    switch (manager.currentState()) {
        default: break;
    }
}

void QuaterbackDebug::throwTest() {
    constexpr sf::Vector2f initialPos = {750.f, 150.f};
    player.setPosition(initialPos);
    engine.getSettings().view.xView = 650.f;
}

void QuaterbackDebug::throwTestRender(sf::RenderTarget &renderTarget) const {
    player.render(renderTarget);
    football.render(renderTarget);
    if (engine.getInputHandler().dragDistance() != sf::Vector2f{}) renderTarget.draw(target);
}

void QuaterbackDebug::throwTestTick(float deltaTime) {
    if (const auto dragDist = engine.getInputHandler().dragDistance(); dragDist != sf::Vector2f{}) {
        target.setPosition(player.getPosition() - dragDist * engine.getSettings().throwScalar);
        engine.getInputHandler().registerReleaseCallback([this] (const sf::Vector2f drag) {
            football.toss(player.getPosition(), player.getPosition() - drag, engine.getSettings().debug.bulletPass);
            engine.getManager().startTimer();
        });
    }

    if (!football.tickMoving(deltaTime)) engine.getManager().endTimer();
}
