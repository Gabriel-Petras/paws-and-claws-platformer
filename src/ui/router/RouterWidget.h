#ifndef ROUTER_WIDGET_H
#define ROUTER_WIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include "ui/options/options.h"
#include "ui/game/game_widget/GameWidget.h"
#include "ui/main_menu/mainmenu.h"

class RouterWidget : public QStackedWidget{
    Q_OBJECT

public:

    RouterWidget();
    GameWidget *gameWidget;
    MainMenu *mainMenu;
    OptionsWidget *optionsWidget;
    QMediaPlayer *bgMusic;
    QAudioOutput *audioOutput;

private:
    bool optionsOpenedFromGame = false;
};

#endif
