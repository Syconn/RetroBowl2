//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include "DataManager.h"
#include "SaveSystem.h"
#include "ShaderManager.h"
#include "TextureAtlas.h"

class ResourceManager {
public:
    explicit ResourceManager(Preferences& preferences): shaders(*this), data(*this), save(preferences) {}
    void tick() const;
    ShaderManager& getShaders();
    TextureAtlas& getAtlas();
private:
    ShaderManager shaders;
    TextureAtlas atlas;
    DataManager data;
    SaveSystem save;
};
