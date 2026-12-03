#ifndef LEVEL_MAKER_WIDGET_H
#define LEVEL_MAKER_WIDGET_H

#include <QWidget>

class LevelMakerWidget : public QWidget {
    Q_OBJECT

public:
    explicit LevelMakerWidget(QWidget *parent = nullptr);

signals:
    void backToLevels();
};

#endif
