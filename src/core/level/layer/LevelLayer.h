#ifndef LEVEL_LAYER_H
#define LEVEL_LAYER_H
#include "eLevelLayerType.h"


class LevelLayer {
public:

    LevelLayer();
    virtual ~LevelLayer() = default;

    virtual eLevelLayerType getType();
};


#endif