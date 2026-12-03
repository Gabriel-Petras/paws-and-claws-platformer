#ifndef LEVEL_H
#define LEVEL_H

#include <vector>

#include "layer/LevelLayer.h"

class Level {
public:
    std::vector<LevelLayer*> layers;

    Level(std::vector<LevelLayer*> layers);
    int getWidth();
    int getHeight();
};

#endif