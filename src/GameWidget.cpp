#include "GameWidget.h"
#include <iostream>

GameWidget::GameWidget(QWidget* parent) : QGraphicsView(parent){
    timer = QTimer();
    game = Game();
    accumulator = 0;
    frames = 0;
    targetFps = 60;
    targetFrameTime = 1000/targetFps;

    game.setup();

    timer.setTimerType(Qt::TimerType::PreciseTimer);
    connect(&timer, &QTimer::timeout, this, &GameWidget::tick);
    timer.start(targetFrameTime);
}

void GameWidget::keyPressEvent(QKeyEvent *e) {
    std::cout << "key press" << std::endl;
}

void GameWidget::keyReleaseEvent(QKeyEvent *e) {
    std::cout << "key release" << std::endl;
}

void GameWidget::mousePressEvent(QMouseEvent *e) {
    std::cout << "mouse press" << std::endl;
}

void GameWidget::resizeEvent(QResizeEvent *e) {
    std::cout << "resize event" << std::endl;
}

void GameWidget::focusOutEvent(QFocusEvent *e) {
    std::cout << "focus out" << std::endl;
}


void GameWidget::loadAssets(){

}

void GameWidget::buildLevel(){

}

void GameWidget::tick(){
    accumulator += targetFrameTime;
    frames++;
    game.update();
}