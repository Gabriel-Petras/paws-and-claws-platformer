#include "ElementWidget.h"

#include <qpen.h>
#include <QGraphicsRectItem>

#include "core/element/Element.h"
#include "ui/asset_library/AssetLibrary.h"
#include "core/asset/eAsset.h"

float worldToPixels = 100;

float worldToScene(float value) {
   return worldToPixels * value;
}

ElementWidget::ElementWidget(Element* element) {
   this->element = element;
   switch (element->getType()) {
      case eElementType::Block:  this->setPixmap(AssetLibrary::getAsset(eAsset::Block));        break;
      case eElementType::Ground: this->setPixmap(AssetLibrary::getAsset(eAsset::BlockCenter1)); break;
      case eElementType::Player: this->setPixmap(AssetLibrary::getAsset(eAsset::Block));        break;
      default:                   this->setPixmap(AssetLibrary::getAsset(eAsset::Block));        break;
   }
}

void ElementWidget::sync(FrameData frameData) {
   float x        = worldToScene(element->getX());
   float y        = -worldToScene(element->getY());
   float width    = worldToScene(element->getWidth());
   float height   = worldToScene(element->getHeight());
   auto angle     = -qRadiansToDegrees(element->getAngle());

   this->setPos(x,y);
   // setRect(QRect(x-width/2,y-height/2,width, height));
   // setRotation(angle);
}