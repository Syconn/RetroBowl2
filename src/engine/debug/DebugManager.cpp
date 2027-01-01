//
// Created by Aidan on 12/20/2026.
//

#include "DebugManager.h"
#include <imgui.h>
#include "../../util/ImGuiHelper.h"
#include "../GameEngine.h"

DebugState &DebugManager::currentState() {
    return debugState;
}

void DebugManager::renderDebugMenu() {
    if (noDebug) return;

    ImGui::Begin("Debug Options");

    ImGui::SliderFloat("Camera X", &engine.getConfiguration().xView, engine.getConfiguration().xViewMin, engine.getConfiguration().xViewMax);
    ImGui::SliderFloat("Camera Y", &engine.getConfiguration().yView, engine.getConfiguration().yViewMin, engine.getConfiguration().yViewMax);

    ImGui::Checkbox("Show CRT Effect", &engine.getPreferences().crtEffect);
    ImGui::SameLine();
    if (ImGui::Button("Randomize Field")) engine.getRenderer().randomField();

    if (engine.getPreferences().crtEffect) ImGui::InputFloat("CRT Strength", &engine.getPreferences().crtStrength, 0.1f, 0.5f, "%.1f");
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
