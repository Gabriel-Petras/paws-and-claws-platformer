#ifndef ELEMENT_WIDGET_H
#define ELEMENT_WIDGET_H

#include <QGraphicsPixmapItem>
#include "core/element/Element.h"
#include "ui/asset_library/eAsset.h"

struct FrameData {
    int currentFrame;
};

class ElementWidget : public QGraphicsPixmapItem {
protected:
    Element* element;
public:
    ElementWidget(Element* element);
    void sync();
    void sync(FrameData frameData);
    void setAsset(eAsset asset);
};

#endif