//
// Created by Aidan on 12/21/2026.
//

#pragma once

#include <imgui.h>
#include <type_traits>

template <typename T> bool EnumDropdown(const char *label, T &selected, const char *const items[], const int itemCount) {
    static_assert(std::is_enum_v<T>, "T must be an enum");

    int current = static_cast<int>(selected);
    if (ImGui::Combo(label, &current, items, itemCount)) {
        selected = static_cast<T>(current);
        return true;
    }

    return false;
}

inline void KeybindButton(const char* label, sf::Keyboard::Scancode& key) {
    static sf::Keyboard::Scancode* waitingForKey = nullptr;

    ImGui::Text("%s", label);
    ImGui::SameLine();

    if (waitingForKey == &key) ImGui::Button("Press a key...");
    else if (ImGui::Button(sf::Keyboard::getDescription(key).toAnsiString().c_str())) waitingForKey = &key;

    if (waitingForKey == &key) {
        for (int i = 0; i < sf::Keyboard::ScancodeCount; i++) {
            if (const auto currentKey = static_cast<sf::Keyboard::Scancode>(i); sf::Keyboard::isKeyPressed(currentKey)) {
                key = currentKey;
                waitingForKey = nullptr;
                break;
            }
        }
    }
}

inline bool StarRating(const char* label, unsigned& rating) {
    bool changed = false;

    ImGui::PushID(label);
    ImGui::Text("%s", label);
    ImGui::SameLine();

    for (int i = 0; i < 10; i++) {
        ImGui::PushID(i);

        if (ImGui::SmallButton(std::to_string(i + 1).c_str())) {
            rating = i + 1;
            changed = true;
        }

        ImGui::SameLine();
        if (i == 9) ImGui::Text("%u Rating", rating);
        ImGui::PopID();
    }
    ImGui::PopID();
    return changed;
}