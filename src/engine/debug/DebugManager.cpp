//
// Created by Aidan on 12/20/2026.
//

#include "DebugManager.h"
#include <imgui.h>

#include "../../util/ImGuiHelper.h"

void DebugManager::renderDebugMenu() {
    if (noDebug) return;

    ImGui::Begin("Debug Options");

    ImGui::SliderFloat("Camera X", &settings.view.xView, settings.view.xViewMin, settings.view.xViewMax);
    if (EnumDropdown("Debug State", debugState, DEBUG_STATE_NAMES, IM_ARRAYSIZE(DEBUG_STATE_NAMES))) for (const auto & instance : instances) instance->start();

    for (const auto & instance : instances) instance->renderMenu();

    ImGui::End();
}

void DebugManager::renderDebugComponents(sf::RenderTarget &target) const {
    if (noDebug) return;
    for (const auto & instance : instances) instance->renderComponents(target);
}

void DebugManager::tick(const float deltaTime) const {
    if (noDebug) return;
    for (const auto & instance : instances) instance->tick(deltaTime);
}
