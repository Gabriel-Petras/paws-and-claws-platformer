#ifndef ELEMENT_H
#define ELEMENT_H

#include <box2d/b2_body.h>

class Element {
protected:
    b2Body* body = nullptr;
    float width = -1;
    float height = -1;
public:
    Element(b2World* world);
    float getAngle();
    float getWidth();
    float getHeight();
    float getX();
    float getY();
};

#endif