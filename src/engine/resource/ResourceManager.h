//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include "DataManager.h"
#include "SaveSystem.h"
#include "TextureAtlas.h"

class ResourceManager {
public:
    explicit ResourceManager(Preferences& preferences): data(*this), save(preferences) {}
    void tick() const;
    TextureAtlas& getAtlas();
private:
    TextureAtlas atlas;
    DataManager data;
    SaveSystem save;
};
