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
   QPixmap pixmap;
   switch (element->getType()) {
      case eElementType::Block:  pixmap = AssetLibrary::getAsset(eAsset::Block);        break;
      case eElementType::Ground: pixmap = AssetLibrary::getAsset(eAsset::BlockCenter1); break;
      case eElementType::Player: pixmap = AssetLibrary::getAsset(eAsset::Block);        break;
      default:                   pixmap = AssetLibrary::getAsset(eAsset::Block);        break;
   }

   setPixmap(pixmap);
   setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
}

void ElementWidget::sync(FrameData frameData) {
   const qreal x        = worldToScene(element->getX());
   const qreal y        = -worldToScene(element->getY());
   const qreal width    = worldToScene(element->getWidth());
   const qreal height   = worldToScene(element->getHeight());
   const qreal angle     = -qRadiansToDegrees(element->getAngle());

   const auto& pixmap = this->pixmap();
   QTransform t;
   t.rotate(angle);
   t.scale(width / pixmap.width(), height / pixmap.height());

   this->setTransform(t);
   this->setPos(x,y);
}