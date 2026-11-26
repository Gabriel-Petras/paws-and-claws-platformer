#ifndef GAME_WORLD_CONTACT_LISTENER_H
#define GAME_WORLD_CONTACT_LISTENER_H

#include "box2d/b2_world_callbacks.h"

class GameWorldContactListener : public b2ContactListener {
public:
    GameWorldContactListener();
    void PreSolve(b2Contact* contact, const b2Manifold* oldManifold) override;
    void BeginContact(b2Contact* contact) override;
    void EndContact(b2Contact* contact) override;
};

#endif
