#include "ElementWidget.h"

#include <qpen.h>
#include <QGraphicsRectItem>

#include "core/element/Element.h"
#include "ui/asset_library/AssetLibrary.h"
#include "ui/asset_library/eAsset.h"
#include "ui/game/game_view/GameView.h"

ElementWidget::ElementWidget(Element* element) {
   this->element = element;
   QPixmap pixmap;
   switch (element->getType()) {
      case eElementType::Block:  pixmap = AssetLibrary::getAsset(eAsset::Dirt);        break;
      case eElementType::Ground: pixmap = AssetLibrary::getAsset(eAsset::DirtCenter1); break;
      case eElementType::Player: pixmap = AssetLibrary::getAsset(eAsset::CharactersCharacter1sprite1);        break;
      default:                   pixmap = AssetLibrary::getAsset(eAsset::Dirt);        break;
   }

   setPixmap(pixmap);
   setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
}

void ElementWidget::sync(FrameData frameData) {
   const qreal x        = GameView::worldToPixels(element->getX());
   const qreal y        = -GameView::worldToPixels(element->getY());
   const qreal width    = GameView::worldToPixels(element->getWidth());
   const qreal height   = GameView::worldToPixels(element->getHeight());
   const qreal angle     = -qRadiansToDegrees(element->getAngle());

   const auto& pixmap = this->pixmap();
   QTransform t;
   t.rotate(angle);
   t.scale(width / pixmap.width(), height / pixmap.height());

   this->setTransform(t);
   this->setPos(x,y);
}

void ElementWidget::sync() {
   const qreal x        = GameView::worldToPixels(element->getX());
   const qreal y        = -GameView::worldToPixels(element->getY());
   const qreal width    = GameView::worldToPixels(element->getWidth());
   const qreal height   = GameView::worldToPixels(element->getHeight());
   const qreal angle     = -qRadiansToDegrees(element->getAngle());

   const auto& pixmap = this->pixmap();
   QTransform t;
   t.rotate(angle);
   t.scale(width / pixmap.width(), height / pixmap.height());

   this->setTransform(t);
   this->setPos(x,y);
}

void ElementWidget::setAsset(eAsset asset) {
    QPixmap pixmap = AssetLibrary::getAsset(asset);
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    sync();
}
