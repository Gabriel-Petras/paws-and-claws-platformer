#ifndef ASSET_LIBRARY_H
#define ASSET_LIBRARY_H

#include "QMap"
#include "QPixmap"
#include "core/asset/eAsset.h"

class AssetLibrary {
private:
    const inline static QMap<eAsset, QPixmap> eAssetToQPixmap = QMap<eAsset, QPixmap>{
            { eAsset::Block,                QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::NotSet,               QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::Block,                QPixmap(QString(":/Tiles/block.png"))},

            { eAsset::BlockPlatformLeft,    QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockPlatformCenter,  QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockPlatformRight,   QPixmap(QString(":/Tiles/block.png"))},

            { eAsset::BlockTopLeft,         QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockTopCenter,       QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockTopRight,        QPixmap(QString(":/Tiles/block.png"))},

            { eAsset::BlockCenterLeft,      QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockCenter1,         QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockCenter2,         QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockCenterRight,     QPixmap(QString(":/Tiles/block.png"))},

            { eAsset::BlockBottomLeft,      QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockBottomCenter,    QPixmap(QString(":/Tiles/block.png"))},
            { eAsset::BlockBottomRight,     QPixmap(QString(":/Tiles/block.png"))},
            };

public:
    AssetLibrary();
    ~AssetLibrary();
};

#endif