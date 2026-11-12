#ifndef GAME_H
#define GAME_H

#include <box2d/b2_world.h>
#include <vector>

#include "Player.h"
#include "Level.h"

class Game {
public:
    std::vector<Element*> elements;

    Game();
    ~Game();

    void update();

private:
    b2World *world;
    Level *level;
    std::vector<Player*> players;

};

#endif