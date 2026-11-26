#ifndef PLAYER_H
#define PLAYER_H

#include "core/element/Element.h"
#include "player_input_state/InputState.h"

class Player : public Element {
public:
    InputState inputState;
    bool canJump = true;

    Player(b2World* world, float x, float y);

    void setVelocity(float x, float y);
    void setVelocity(b2Vec2);
    b2Vec2 getVelocity();

    eElementType getType() override;
};

#endif