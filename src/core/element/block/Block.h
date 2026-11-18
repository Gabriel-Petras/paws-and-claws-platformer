#ifndef BLOCK_H
#define BLOCK_H

#include "../Element.h"

class Block : public Element {
public:
    Block(b2World* world, float x, float y, float width, float height);
};

#endif