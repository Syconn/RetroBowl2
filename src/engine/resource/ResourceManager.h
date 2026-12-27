//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include "../../util/Configuration.h"
#include "DataManager.h"
#include "TextureAtlas.h"

class ResourceManager {
public:
    ResourceManager(): data(*this) {}
    DataManager& getData();
    TextureAtlas& getAtlas();
private:
    TextureAtlas atlas;
    DataManager data;
    Debug debug;
    
};
