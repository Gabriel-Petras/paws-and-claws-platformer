#ifndef DECORATION_LEVEL_LAYER_H
#define DECORATION_LEVEL_LAYER_H

#include <vector>

#include "core/level/layer/LevelLayer.h"
#include "eDecorationLevelLayer.h"

class DecorationLevelLayer : public LevelLayer{
public:
    std::vector<std::vector<eDecorationLevelLayer>> grid;


    DecorationLevelLayer();

    eLevelLayerType getType() override;
};


#endif
