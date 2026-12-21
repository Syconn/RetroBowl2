//
// Created by Aidan on 12/21/2026.
//

#pragma once

#include <imgui.h>
#include <type_traits>

template <typename T>
bool EnumDropdown(const char* label, T& selected, const char* const items[], int itemCount) {
    static_assert(std::is_enum_v<T>, "T must be an enum");

    int current = static_cast<int>(selected);
    if (ImGui::Combo(label, &current, items, itemCount)) {
        selected = static_cast<T>(current);
        return true;
    }

    return false;
}