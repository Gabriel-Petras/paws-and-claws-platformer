#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QPushButton>
#include <QWidget>

#include "ui/game/game_view/GameView.h"

class GameWidget : public QWidget{
    Q_OBJECT

public:
    GameWidget();
    QPushButton *menuButton;
    QLabel *timerLabel;
    GameView *gameView;
};

#endif