#ifndef ELEMENT_WIDGET_H
#define ELEMENT_WIDGET_H

#include <QGraphicsRectItem>
#include "../../core/element/Element.h"

class ElementWidget : public QGraphicsRectItem {
protected:
    Element* element;
public:
    ElementWidget(Element* element, QGraphicsItem *parent = nullptr);
    void sync();
};

#endif