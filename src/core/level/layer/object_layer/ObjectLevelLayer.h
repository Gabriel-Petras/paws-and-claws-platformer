#ifndef OBJECT_LEVEL_LAYER_H
#define OBJECT_LEVEL_LAYER_H

#include <vector>

#include "eObjectLevelLayer.h"
#include "core/level/layer/LevelLayer.h"


class ObjectLevelLayer : public LevelLayer {

public:
    std::vector<std::vector<eObjectLevelLayer>> objects;

    ObjectLevelLayer();
    eLevelLayerType getType() override;
};


#endif
