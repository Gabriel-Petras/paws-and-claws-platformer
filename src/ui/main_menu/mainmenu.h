#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>
#include <QGraphicsView>
#include <QPushButton>
#include <QLabel>
#include <QPaintEvent>
#include <QTimer>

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
    int drawGround(QPainter& painter);


    QPixmap sheet;
    QPixmap clouds;
    QPixmap ground;
    QPixmap dirt;


    QPixmap dogSheet;
    std::array<int, 3> tailFrames = {0,1,2};
    const std::array<int,5> tailFramesSteps = {0,1,2,1,0};
    int tailWagPosition = 0;
    int tailWagsLeft = 0;
    bool isPaused = false;
    QTimer* tailTimer = nullptr;
    void drawDog(QPainter& painter, int groundY);
    void setupTailAnimation();

    QPixmap catSheet;
    std::array<int, 2> blinkFrames = {0, 1};
    const std::array<int, 3> blinkSteps = {0, 1, 0};
    int blinkPosition = 0;
    int blinksLeft = 0;
    bool isCatPaused = false;
    QTimer* blinkTimer = nullptr;
    void drawCat(QPainter& painter, int groundY);
    void setupBlinkAnimation();

protected:
    void paintEvent(QPaintEvent* event) override;

};

#endif // MAINMENU_H
