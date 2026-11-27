#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>
#include <QGraphicsView>
#include <QPushButton>
#include <QLabel>
#include <QPaintEvent>


class MainMenu : public QWidget {
    Q_OBJECT
public:
    MainMenu(QWidget *parent = nullptr);

signals:
    void startGame();
    void openLevels();
    void openHowTo();
    void openOptions();
    void quit();
private:
    QPushButton *buttonPlay;
    QPushButton *buttonLevels;
    QPushButton *buttonQuit;
    QPushButton *buttonHowTo;
    QPushButton *buttonOptions;

    QLabel *titleLabel;

    void setupClouds();
protected:
    void paintEvent(QPaintEvent* event) override;

};

#endif // MAINMENU_H
