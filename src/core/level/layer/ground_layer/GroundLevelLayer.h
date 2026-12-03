#ifndef BLOCK_LEVEL_LAYER_H
#define BLOCK_LEVEL_LAYER_H

#include <vector>

#include "eGroundLevelLayer.h"
#include "core/level/layer/LevelLayer.h"


class GroundLevelLayer : public LevelLayer {

public:
    std::vector<std::vector<eGroundLevelLayer>> grid;

    GroundLevelLayer();

    eLevelLayerType getType() override;
};


#endif
