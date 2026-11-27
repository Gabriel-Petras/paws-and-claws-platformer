#ifndef ELEMENT_H
#define ELEMENT_H

#include <box2d/b2_body.h>

#include "eElementType.h"

class Element {
protected:
    b2Body* body = nullptr;
    float width = -1;
    float height = -1;
public:
    Element(b2World* world);
    virtual ~Element() = default;

    float getAngle();
    float getWidth();
    float getHeight();
    float getX();
    float getY();

    virtual eElementType getType();
};

#endif