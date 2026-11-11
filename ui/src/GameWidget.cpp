#include <iostream>
#include <QSet>
#include <QTimer>
#include <QKeyEvent>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QBrush>

#include "../include/GameWidget.h"
#include "../../core/include/Game.h"

GameWidget::GameWidget(QWidget* parent) : QGraphicsView(parent){
    game = Game();
    pressedKeys = QSet<int>();
    accumulator = 0.0;
    frames = 0;
    targetFps = 60;
    targetFrameTime = 1000.0/targetFps;

    scene = new QGraphicsScene(this);
    this->setScene(scene);

    game.setup();

    timer.setTimerType(Qt::TimerType::PreciseTimer);
    connect(&timer, &QTimer::timeout, this, &GameWidget::tick);
    timer.start(targetFrameTime);
}

void GameWidget::keyPressEvent(QKeyEvent *e) {
    if(!e->isAutoRepeat()){
        pressedKeys.insert(e->key());
    }
    QGraphicsView::keyPressEvent(e);
}

void GameWidget::keyReleaseEvent(QKeyEvent *e) {
    if(!e->isAutoRepeat() && pressedKeys.contains(e->key())){
        pressedKeys.remove(e->key());
    }
    QGraphicsView::keyReleaseEvent(e);
}

void GameWidget::mousePressEvent(QMouseEvent *e) {
    // std::cout << "mouse press" << std::endl;
}

void GameWidget::resizeEvent(QResizeEvent *e) {
    // std::cout << "resize event" << std::endl;
}

void GameWidget::focusOutEvent(QFocusEvent *e) {
    // std::cout << "focus out" << std::endl;
}

void GameWidget::tick(){
    //input
    for(const auto& key : pressedKeys){
        if(key==Qt::Key_W){
            // x--;
            std::cout<<"player 1 up" << std::endl;
        }
        if(key==Qt::Key_A){
            // y--;
            std::cout<<"player 1 left" << std::endl;
        }
        if(key==Qt::Key_D){
            // y++;
            std::cout<<"player 1 right" << std::endl;
        }
        if(key==Qt::Key_S){
            // x++;
            std::cout<<"player 1 down" << std::endl;
        }

        if(key==Qt::Key_Up)std::cout<<"player 2 up" << std::endl;
        if(key==Qt::Key_Left)std::cout<<"player 2 left" << std::endl;
        if(key==Qt::Key_Right)std::cout<<"player 2 right" << std::endl;
    }


    // update
    accumulator += targetFrameTime;
    frames++;
    game.update();

    //draw
    // item->setPos(x,y);
}