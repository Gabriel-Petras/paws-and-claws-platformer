#ifndef LEVEL_H
#define LEVEL_H

#include <vector>

#include "layer/LevelLayer.h"

class Level {
public:
    int width, height;
    std::vector<LevelLayer> layers;

    Level(int width, int height, std::vector<LevelLayer> layers);
};

#endif