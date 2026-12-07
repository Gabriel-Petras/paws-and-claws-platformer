#ifndef STYLE_LIBRARY_H
#define STYLE_LIBRARY_H

#include "QMap"
#include "QString"
#include "eStyle.h"

class StyleLibrary {
private:
    const inline static QMap<eStyle, QString> eStyleToQString = QMap<eStyle, QString>{
        { eStyle::Mainmenu, QString(":/Styles/mainmenu.qss")},
        { eStyle::Options,  QString(":/Styles/options.qss")},
    };

public:
    static QString getStyle(eStyle value) {
        return eStyleToQString.value(value);
    }
};

#endif
