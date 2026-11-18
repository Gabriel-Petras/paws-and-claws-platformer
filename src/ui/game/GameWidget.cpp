#include <iostream>
#include <QKeyEvent>
#include <QGraphicsRectItem>

#include "GameWidget.h"
#include "../../core/game/Game.h"

GameWidget::GameWidget(QWidget* parent) : QGraphicsView(parent){
    game = new Game();

    pressedKeys = QSet<int>();
    accumulator = 0.0;
    frames = 0;
    targetFps = 60;
    targetFrameTime = 1000.0/targetFps;

    scene = new QGraphicsScene(this);
    this->setScene(scene);

    rect = new QGraphicsRectItem(QRect(10,10,50,50));
    rect->setBrush(Qt::blue);
    rect->setPen(QPen(Qt::black));
    scene->addItem(rect);

    for (const auto element : game->elements) {
        auto e = new ElementWidget(element);
        elementWidgets.append(e);
        scene->addItem(e);
    }
    for (const auto player : game->players) {
        auto e = new ElementWidget(player);
        playerWidgets.append(e);
        scene->addItem(e);
    }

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
        float speed = 0.3;
        if(key==Qt::Key_W){
            game->players[0]->setVelocity(0,speed);
        }
        if(key==Qt::Key_A){
            game->players[0]->setVelocity(-speed,0);
        }
        if(key==Qt::Key_D){
            game->players[0]->setVelocity(speed,0);
        }
        // if(key==Qt::Key_S){
        //     rect->moveBy(0,2);
        // }

        if(key==Qt::Key_Up)std::cout<<"player 2 up" << std::endl;
        if(key==Qt::Key_Left)std::cout<<"player 2 left" << std::endl;
        if(key==Qt::Key_Right)std::cout<<"player 2 right" << std::endl;
    }


    // update
    accumulator += targetFrameTime;
    frames++;
    game->update();
    float x = game->elements.back()->getX();

    //draw
    for(auto e : elementWidgets) {
        e->sync();
    }
    for(auto e : playerWidgets) {
        e->sync();
    }
}