#ifndef PLAYER_H
#define PLAYER_H

#include "core/element/Element.h"

class Player : public Element {
public:
    Player(b2World* world, float x, float y);

    void setVelocity(float x, float y);

    eElementType getType() override;
};

#endif