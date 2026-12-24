//
// Created by Aidan on 12/22/2026.
//

#include "QuaterbackDebug.h"
#include "DebugManager.h"
#include "../GameEngine.h"

#include <imgui.h>

void QuaterbackDebug::renderMenu() {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            if (ImGui::Button("Start Test")) throwTest();
            break;
        default: break;
    }
}

void QuaterbackDebug::renderComponents(sf::RenderTarget &target) {
    switch (manager.currentState()) {
        case DebugState::THROWING_TEST:
            throwTestRender(target);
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
    player.setPosition({650.f, 150.f});
    engine.getSettings().view.xView = 650.f;
}

void QuaterbackDebug::throwTestRender(sf::RenderTarget &target) const {
    player.render(target);
}

void QuaterbackDebug::throwTestTick(float deltaTime) {
    if (const auto dragDist = engine.getInputHandler().dragDistance(); dragDist != sf::Vector2i{}) {
        engine.getManager().setDebugText(std::to_string(dragDist.x) + "X " + std::to_string(dragDist.y) + "Y");
    }
}
