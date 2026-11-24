#include "Element.h"

Element::Element(b2World* world) {

}


float Element::getAngle() {
    return body->GetAngle();
}

float Element::getWidth() {
    return width;
}

float Element::getHeight() {
    return height;
}

float Element::getX() {
    return body->GetPosition().x;
}

float Element::getY() {
    return body->GetPosition().y;
}

eElementType Element::getType() {
    return eElementType::NotSet;
}
