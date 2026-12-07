#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QPushButton>
#include <QWidget>

#include "ui/game/game_view/GameView.h"
#include "ui/options/options.h"

class GameWidget : public QWidget{
    Q_OBJECT

public:
    GameWidget();
    QPushButton *menuButton;
    QLabel *timerLabel;
    GameView *gameView;
    
    void setControls(const PlayerControls &p1, const PlayerControls &p2) {
        if (gameView) {
            gameView->setControls(p1, p2);
        }
    }

    void setSkins(eAsset p1Skin, eAsset p2Skin) {
        if (gameView) {
            gameView->setSkins(p1Skin, p2Skin);
        }
    }

signals:
    void returnToMainMenu();
    void openOptions();
};

#endif