#include "Level.h"

#include <utility>

Level::Level(int width, int height, std::vector<LevelLayer> layers) {
    this->width = width;
    this->height = height;
    this->layers = std::move(layers);
}