//#include "mainwindow.h"
#include "ui/main_menu/mainmenu.h"
#include "ui/game/GameWidget.h"
#include "ui/main_window/MainWindow.h"
#include <QApplication>

#include<QFontDatabase>
#include<QDebug>

int main(int argc, char *argv[])
{
    QApplication a = QApplication(argc, argv);
    int fontId = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    qDebug() << "Loaded font families:" << QFontDatabase::applicationFontFamilies(fontId);

    //MainWindow w;
    // w.show();
    MainMenu meni;
    meni.resize(800,400);
    meni.show();



    QObject::connect(&meni, &MainMenu::startGame, [&](){
        meni.hide();

        GameWidget *gameWindow = new GameWidget();
        gameWindow->setAttribute(Qt::WA_DeleteOnClose);
        gameWindow->resize(800,600);
        QObject::connect(gameWindow, &QWidget::destroyed, [&](){
            meni.show();
        });
        gameWindow->show();
    });

    return QApplication::exec();
}
