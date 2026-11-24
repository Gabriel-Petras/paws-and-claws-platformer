#include "Block.h"

#include "core/element/Element.h"

#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_fixture.h>
#include <box2d/b2_world.h>

Block::Block(b2World* world,float x, float y, float width, float height) : Element(world) {
    this->width = width;
    this->height = height;

    b2BodyDef bd;
    bd.type = b2_dynamicBody;
    bd.position.Set(x,y);
    bd.allowSleep = false;

    b2PolygonShape shape;
    shape.SetAsBox(width/2, height/2);

    b2FixtureDef fd;
    fd.shape = &shape;
    fd.density = 1.0f;
    fd.friction = 0.6f;

    this->body = world->CreateBody(&bd);
    body->CreateFixture(&fd);
}

eElementType Block::getType() {
    return eElementType::Block;
}
