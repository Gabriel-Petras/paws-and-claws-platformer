#include "Player.h"

#include "core/element/Element.h"

#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_fixture.h>
#include <box2d/b2_world.h>
#include <box2d/b2_circle_shape.h>

#include "core/game/Game.h"

Player::Player(b2World* world, float x, float y) : Element(world) {
    width = Game::TILE_SIZE*2;
    height = Game::TILE_SIZE*2;

    b2BodyDef bd;
    bd.userData.pointer = reinterpret_cast<uintptr_t>(this);
    bd.type = b2_dynamicBody;
    bd.position.Set(x, y);
    bd.allowSleep = false;
    bd.fixedRotation = true;

    b2CircleShape shape;
    shape.m_radius = width / 2.0f;

    b2FixtureDef fd;
    fd.userData.pointer = reinterpret_cast<uintptr_t>(this);
    fd.shape = &shape;
    fd.density = 1.0f;
    fd.friction = 0.5f;

    this->body = world->CreateBody(&bd);
    body->CreateFixture(&fd);
}

void Player::setVelocity(float x, float y) {
    this->body->SetLinearVelocity(b2Vec2(x, y));
}

void Player::setVelocity(b2Vec2 velocity) {
    this->body->SetLinearVelocity(velocity);
}

b2Vec2 Player::getVelocity() {
    return this->body->GetLinearVelocity();
}

eElementType Player::getType() {
    return eElementType::Player;
}