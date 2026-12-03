#ifndef GAME_H
#define GAME_H

#include <box2d/b2_world.h>
#include <vector>

#include "core/element/player/Player.h"
#include "core/level/Level.h"

class Game {

public:
    static constexpr float TILE_SIZE = 0.1f;

    std::vector<Element*> elements;
    std::vector<Player*> players;
    b2World *world;
    Level *level;

    Game();
    ~Game();

    void update();
    void loadLevel(Level *level);
    void restartLevel();
};

#endif