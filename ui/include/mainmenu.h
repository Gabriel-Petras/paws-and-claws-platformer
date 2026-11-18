#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>
#include <QGraphicsView>
#include <QPushButton>

class MainMenu : public QWidget {
    Q_OBJECT
public:
    MainMenu(QWidget *parent = nullptr);

signals:
    void startGame();
    void openLevels();
private:
    QPushButton *buttonPlay;
    QPushButton *buttonLevels;
    QPushButton *buttonQuit;

};

#endif // MAINMENU_H
