#include "ui/main_menu/mainmenu.h"
#include "game/game_view/GameView.h"
#include "ui/main_window/MainWindow.h"
#include "ui/options/options.h"
#include <QApplication>

#include<QFontDatabase>
#include<QDebug>

int main(int argc, char *argv[])
{
    QApplication a = QApplication(argc, argv);

    int fontId = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    qDebug() << "Loaded font families:" << QFontDatabase::applicationFontFamilies(fontId);

    MainWindow w;
    w.show();
    return QApplication::exec();
}
