#ifndef LEVEL_MAKER_WIDGET_H
#define LEVEL_MAKER_WIDGET_H

#include <QWidget>
#include <QString>

#include "core/level/CustomLevelStorage.h"

class QListWidget;
class QPushButton;

class LevelMakerWidget : public QWidget {
    Q_OBJECT

public:
    explicit LevelMakerWidget(QWidget *parent = nullptr);
    void startNewLevel();
    bool editLevel(const CustomLevel &level, QString *errorMessage = nullptr);

signals:
    void backToLevels();
    void customLevelsChanged();

private:
    QWidget *canvasWidget = nullptr;
    QListWidget *layerListWidget = nullptr;
    QPushButton *deleteLevelButton = nullptr;
    QString currentLevelId;
    QString currentLevelName;
};

#endif
