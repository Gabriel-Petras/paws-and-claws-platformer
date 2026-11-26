#ifndef PAWS_AND_CLAWS_PLATFORMER_BLOCKLEVELLAYER_H
#define PAWS_AND_CLAWS_PLATFORMER_BLOCKLEVELLAYER_H
#include "core/level/layer/LevelLayer.h"


class BlockLevelLayer : public LevelLayer {
public:
    BlockLevelLayer();
    eLevelLayerType getType() override;
};


#endif //PAWS_AND_CLAWS_PLATFORMER_BLOCKLEVELLAYER_H
