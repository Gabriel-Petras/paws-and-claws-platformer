#include "GameWorldContactListener.h"

#include "box2d/b2_contact.h"
#include "core/element/Element.h"
#include "core/element/player/Player.h"

GameWorldContactListener::GameWorldContactListener() {

};

void GameWorldContactListener::PreSolve(b2Contact* contact, const b2Manifold* oldManifold) {

}

void GameWorldContactListener::BeginContact(b2Contact* contact) {
    Player *player = nullptr;
    Element *other = nullptr;

    auto* element1 = reinterpret_cast<Element *>(contact->GetFixtureA()->GetUserData().pointer);
    auto* element2 = reinterpret_cast<Element *>(contact->GetFixtureB()->GetUserData().pointer);

    if (element1 != nullptr && element1->getType() == eElementType::Player) {
        player = dynamic_cast<Player *>(element1);
        other = element2;
    }

    if (element2 != nullptr && element2->getType() == eElementType::Player) {
        player = dynamic_cast<Player *>(element2);
        other = element1;
    }

    if (player == nullptr) return;

    player->canJump = true;
}

void GameWorldContactListener::EndContact(b2Contact* contact) {

}
