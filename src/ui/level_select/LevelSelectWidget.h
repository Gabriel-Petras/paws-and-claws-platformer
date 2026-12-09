#ifndef LEVEL_SELECT_WIDGET_H
#define LEVEL_SELECT_WIDGET_H

#include <QWidget>

#include "core/level/CustomLevelStorage.h"

class QPushButton;
class QGridLayout;

class LevelSelectWidget : public QWidget {
    Q_OBJECT

public:
    explicit LevelSelectWidget(QWidget *parent = nullptr);
    void refreshCustomLevels();

signals:
    void backToMenu();
    void levelSelected(int levelNumber, bool isCustomMap);
    void createLevelRequested();
    void editCustomLevelRequested(const CustomLevel &level);

private:
    QPushButton *backButton;
    QGridLayout *customLevelsGrid = nullptr;
};

#endif
