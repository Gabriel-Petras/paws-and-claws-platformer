#include "Player.h"

#include "core/element/Element.h"

#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_fixture.h>
#include <box2d/b2_world.h>

Player::Player(b2World* world,float x, float y) : Element(world) {
    width = 0.5f;
    height = 0.5f;

    b2BodyDef bd;
    bd.type = b2_dynamicBody;
    bd.position.Set(x,y);
    bd.allowSleep = false;

    b2PolygonShape shape;
    shape.SetAsBox(width/2, height/2);

    b2FixtureDef fd;
    fd.shape = &shape;
    fd.density = 1.0f;
    fd.friction = 0.0f;

    this->body = world->CreateBody(&bd);
    body->CreateFixture(&fd);
}

void Player::setVelocity(float x, float y) {
    this->body->SetLinearVelocity(b2Vec2(x,y));
}

eElementType Player::getType() {
    return eElementType::Player;
}