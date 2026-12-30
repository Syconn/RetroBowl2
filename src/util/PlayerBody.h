//
// Created by Aidan on 12/30/2026.
//

#pragma once
#include "../engine/resource/TextureAtlas.h"
#include "../engine/resource/textures/SpriteSheet.h"

struct PlayerBody {
    SpriteSheet visual;

    PlayerBody(TextureAtlas& atlas, const std::string& id, const std::function<std::string()> &func): visual(atlas, id, func) {}
};