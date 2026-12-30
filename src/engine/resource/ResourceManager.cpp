//
// Created by Aidan on 12/25/2026.
//

#include "ResourceManager.h"

void ResourceManager::tick() const {
    save.tick();
}

DataManager &ResourceManager::getData() {
    return data;
}

ShaderManager &ResourceManager::getShaders() {
    return shaders;
}

TextureAtlas &ResourceManager::getAtlas() {
    return atlas;
}