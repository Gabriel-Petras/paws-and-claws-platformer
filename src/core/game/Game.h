#ifndef GAME_H
#define GAME_H

#include <box2d/b2_world.h>
#include <vector>

#include "../element/player/Player.h"
#include "../level/Level.h"

class Game {
public:
    std::vector<Element*> elements;
    std::vector<Player*> players;

    Game();
    ~Game();

    void update();

private:
    b2World *world;
    Level *level;

};

#endif