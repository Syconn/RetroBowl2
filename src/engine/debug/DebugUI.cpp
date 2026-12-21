//
// Created by Aidan on 12/20/2026.
//

#include "DebugUI.h"
#include <imgui.h>

void DebugUI::renderDebug() const {
    if (noDebug) return;

    ImGui::Begin("Debug Options");

    ImGui::SliderFloat("Camera X", &settings.view.xView, settings.view.xViewMin, settings.view.xViewMax);

    ImGui::End();
}
