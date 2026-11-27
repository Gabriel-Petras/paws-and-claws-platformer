#ifndef GROUND_H
#define GROUND_H

#include "core/element/Element.h"

class Ground : public Element {
public:
    Ground(b2World* world, float x, float y, float width, float height);

    eElementType getType() override;
};

#endif
