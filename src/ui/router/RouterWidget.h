#ifndef ROUTER_WIDGET_H
#define ROUTER_WIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include "ui/options/options.h"
#include "ui/game/game_widget/GameWidget.h"
#include "ui/main_menu/mainmenu.h"
#include "ui/level_select/LevelSelectWidget.h"
#include "ui/level_maker/LevelMakerWidget.h"

class RouterWidget : public QStackedWidget{
    Q_OBJECT

public:

    RouterWidget();
    GameWidget *gameWidget;
    MainMenu *mainMenu;
    OptionsWidget *optionsWidget;
    LevelSelectWidget *levelSelectWidget;
    LevelMakerWidget *levelMakerWidget;
    QMediaPlayer *bgMusic;
    QAudioOutput *audioOutput;

private:
    bool optionsOpenedFromGame = false;
};

#endif
