#ifndef LEVEL_LAYER_H
#define LEVEL_LAYER_H
#include "eLevelLayerType.h"


class LevelLayer {
public:
    LevelLayer();
    virtual eLevelLayerType getType();
};


#endif