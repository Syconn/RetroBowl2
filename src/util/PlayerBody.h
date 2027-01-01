//
// Created by Aidan on 12/30/2026.
//

#pragma once
#include "../engine/resource/ResourceManager.h"
#include "../engine/resource/textures/SpriteSheet.h"

struct PlayerBody {
    SpriteSheet visual;
    PlayerUniform uniform;

    PlayerBody(ResourceManager& manager, const std::string& id, const std::function<std::string()> &func): visual(manager.getAtlas(), id, func), uniform(manager.getData()) {}
};