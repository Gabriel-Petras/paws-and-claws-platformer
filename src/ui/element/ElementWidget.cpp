#include "ElementWidget.h"

#include <qpen.h>
#include <QGraphicsRectItem>

#include "../../core/element/Element.h"

float worldToPixels = 100;

float worldToScene(float value) {
   return worldToPixels * value;
}

ElementWidget::ElementWidget(Element* element, QGraphicsItem *parent) : QGraphicsRectItem(parent) {
   this->element = element;
   setBrush(Qt::blue);
   setPen(QPen(Qt::black));
   // setTransformOriginPoint(rect().center());
   sync();
}

void ElementWidget::sync() {
   float x        = worldToScene(element->getX());
   float y        = -worldToScene(element->getY());
   float width    = worldToScene(element->getWidth());
   float height   = worldToScene(element->getHeight());
   auto angle     = -qRadiansToDegrees(element->getAngle());

   setRect(QRect(x-width/2,y-height/2,width, height));
   // setRotation(angle);
}