//
// Created by Aidan on 12/22/2026.
//

#include "QuaterbackDebug.h"
#include "DebugManager.h"
#include "../GameEngine.h"

#include <imgui.h>
#include "../../util/ImGuiHelper.h"

QuaterbackDebug::QuaterbackDebug(DebugManager &manager, GameEngine &engine): DebugInstance(manager, engine), player(engine.getResources()), football(engine.getResources().getAtlas()) {}

void QuaterbackDebug::renderMenu() {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            if (ImGui::InputFloat("Throw Drag Scalar", &engine.getPreferences().throwScalar, 0.5f, 1.f, "%.1f")) engine.getPreferences().dirty = true;
            StarRating("Strength Rating", player.getAttributes().strength);
            StarRating("Accuracy Rating", player.getAttributes().special);
            if (ImGui::Button("Randomize Uniform")) player.randomUniform();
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

void QuaterbackDebug::throwTest() const {
    constexpr sf::Vector2f initialPos = {750.f, 150.f};
    player.setPosition(initialPos);
    engine.getConfiguration().xView = 650.f;
}

void QuaterbackDebug::throwTestRender(sf::RenderTarget &renderTarget) {
    player.render(renderTarget);
    football.render(renderTarget);
    if (engine.getInputHandler().dragDistance() != sf::Vector2f{}) throwPath.render(renderTarget);
}

void QuaterbackDebug::throwTestTick(const float deltaTime) { // TODO look at Gemini stamina System
    if (const auto dragDist = engine.getInputHandler().dragDistance(); dragDist != sf::Vector2f{}) {
        const auto fixedThrowVector = [&](const sf::Vector2f drag){
            return drag.normalized() * std::min(player.getThrowDistance(engine.getConfiguration().bulletPass), drag.length());
        };

        throwPath.setup(player.getPosition(), player.getPosition() - fixedThrowVector(dragDist * engine.getPreferences().throwScalar), player.getAttributes().special, engine.getConfiguration().bulletPass);
        engine.getInputHandler().registerReleaseCallback([this, fixedThrowVector] (const sf::Vector2f drag) {
            football.toss(player.getPosition(), player.getPosition() - fixedThrowVector(drag), engine.getConfiguration().bulletPass);
            engine.getManager().startTimer();
        });
    }

    if (!football.tickMoving(deltaTime)) engine.getManager().endTimer();
    throwPath.tick(deltaTime);
}
