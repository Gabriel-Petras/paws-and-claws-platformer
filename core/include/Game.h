#ifndef GAME_H
#define GAME_H

#include <box2d/b2_world.h>

#include "Player.h"
#include "Level.h"
#include<vector>

class Game {
public:
    Game();
    ~Game();

    void setup();
    void update();

private:
    b2World *world;
    Level *level;
    std::vector<Player> *players;
};

#endif