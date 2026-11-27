#include "AssetLibrary.h"

QPixmap AssetLibrary::getAsset(eAsset asset) {
    const auto pixmap = QPixmap(eAssetToQPixmap.value(asset));
    return pixmap;
}
