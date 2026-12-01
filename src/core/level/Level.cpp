#include "Level.h"

#include "core/level/layer/LevelLayer.h"
#include "core/level/layer/eLevelLayerType.h"
#include "layer/decoration_layer/DecorationLevelLayer.h"
#include "layer/ground_layer/GroundLevelLayer.h"

Level::Level(std::vector<LevelLayer*> layers) {
    this->layers = layers;
}

int Level::getWidth() {
    for (LevelLayer* layer : this->layers) {
        if (layer->getType() == eLevelLayerType::GroundLayer) {
            return ((GroundLevelLayer*)layer)->grid.size();
        }
        if (layer->getType() == eLevelLayerType::DecorationLayer) {
            return ((DecorationLevelLayer*)layer)->grid.size();
        }
    }
    return -1;
}

int Level::getHeight() {
    for (LevelLayer* layer : this->layers) {
        if (layer->getType() == eLevelLayerType::GroundLayer) {
            return ((GroundLevelLayer*)layer)->grid[0].size();
        }
        if (layer->getType() == eLevelLayerType::DecorationLayer) {
            return ((DecorationLevelLayer*)layer)->grid[0].size();
        }
    }
    return -1;
}