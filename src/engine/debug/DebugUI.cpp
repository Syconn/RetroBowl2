//
// Created by Aidan on 12/20/2026.
//

#include "DebugUI.h"
#include <imgui.h>

#include "../../util/ImGuiHelper.h"

void DebugUI::render() {
    if (noDebug) return;

    ImGui::Begin("Debug Options");

    ImGui::SliderFloat("Camera X", &settings.view.xView, settings.view.xViewMin, settings.view.xViewMax);
    EnumDropdown("Debug State", debugState, DEBUG_STATE_NAMES, IM_ARRAYSIZE(DEBUG_STATE_NAMES));

    ImGui::End();
}

void DebugUI::tick(float deltaTime) {

}
