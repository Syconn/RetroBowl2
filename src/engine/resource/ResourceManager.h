//
// Created by Aidan on 12/25/2026.
//

#pragma once
#include "DataManager.h"

class ResourceManager {
public:
    ResourceManager(): data(*this) {}
    DataManager& getData();
private:
    DataManager data;
};
