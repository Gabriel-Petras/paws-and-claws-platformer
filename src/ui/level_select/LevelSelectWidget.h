#ifndef LEVEL_SELECT_WIDGET_H
#define LEVEL_SELECT_WIDGET_H

#include <QWidget>

class QPushButton;

class LevelSelectWidget : public QWidget {
    Q_OBJECT

public:
    explicit LevelSelectWidget(QWidget *parent = nullptr);

signals:
    void backToMenu();
    void levelSelected(int levelNumber, bool isCustomMap);
    void createLevelRequested();

private:
    QPushButton *backButton;
};

#endif
