#ifndef GAME_H
#define GAME_H

#include "Element.h"

class Game : public Element {
public:
    Game();
    ~Game();

    void setup();
    void update();
};

#endif