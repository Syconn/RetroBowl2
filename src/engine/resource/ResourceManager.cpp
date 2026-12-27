//
// Created by Aidan on 12/25/2026.
//

#include "ResourceManager.h"

void ResourceManager::tick() const {
    save.tick();
}

TextureAtlas &ResourceManager::getAtlas() {
    return atlas;
}