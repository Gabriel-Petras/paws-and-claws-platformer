#include <iostream>
#include <QKeyEvent>
#include <QList>
#include <QString>

#include "GameView.h"
#include "core/game/Game.h"
#include "core/level/layer/ground_layer/GroundLevelLayer.h"

GameView::GameView(QWidget* parent) : QGraphicsView(parent){
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setDragMode(QGraphicsView::NoDrag);
    setAlignment(Qt::AlignCenter);
    setTransformationAnchor(QGraphicsView::NoAnchor);
    setResizeAnchor(QGraphicsView::NoAnchor);

    game = new Game();
    int width = 40, height = 30;
    auto *layer = new GroundLevelLayer();

    layer->grid.resize(width);
    for (auto& column : layer->grid) {
        column.resize(height, eGroundLevelLayer::Air);
    }

    for (int i = 0; i<width;i++) {
        layer->grid[i][0] = eGroundLevelLayer::Dirt;
        layer->grid[i][height-1] = eGroundLevelLayer::Dirt;
    }
    for (int j = 0; j<height;j++) {
        layer->grid[0][j] = eGroundLevelLayer::Dirt;
        layer->grid[width-1][j] = eGroundLevelLayer::Dirt;
    }

    auto *level = new Level(std::vector<LevelLayer*>{layer});

    game->loadLevel(level);
    game->restartLevel();

    pressedKeys = QSet<int>();
    accumulator = 0.0;
    frames = 0;
    targetFps = 60;
    targetFrameTime = 1000.0/targetFps;

    scene = new QGraphicsScene(this);
    this->setScene(scene);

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

    for (auto *widget : elementWidgets) {
        widget->sync();
    }
    for (auto *widget : playerWidgets) {
        widget->sync();
    }

    const qreal tilePixels = worldToPixels(Game::TILE_SIZE);
    const qreal levelWidthPixels = game->level->getWidth() * tilePixels;
    const qreal levelHeightPixels = game->level->getHeight() * tilePixels;
    scene->setSceneRect(
        -tilePixels / 2,
        -levelHeightPixels + tilePixels / 2,
        levelWidthPixels,
        levelHeightPixels
    );

    fitLevel();

    timer.setTimerType(Qt::TimerType::PreciseTimer);
    connect(&timer, &QTimer::timeout, this, &GameView::tick);
    //timer.start(targetFrameTime);
}

void GameView::keyPressEvent(QKeyEvent *e) {
    if(!e->isAutoRepeat()){
        pressedKeys.insert(e->key());
    }
    QGraphicsView::keyPressEvent(e);
}

void GameView::keyReleaseEvent(QKeyEvent *e) {
    if(!e->isAutoRepeat() && pressedKeys.contains(e->key())){
        pressedKeys.remove(e->key());
    }
    QGraphicsView::keyReleaseEvent(e);
}

void GameView::mousePressEvent(QMouseEvent *e) {
    // std::cout << "mouse press" << std::endl;
}

void GameView::resizeEvent(QResizeEvent *e) {
    QGraphicsView::resizeEvent(e);
    fitLevel();
}

void GameView::fitLevel() {
    if (scene == nullptr || scene->sceneRect().isEmpty()) {
        return;
    }
    if (viewport()->width() <= 0 || viewport()->height() <= 0) {
        return;
    }

    fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void GameView::focusOutEvent(QFocusEvent *e) {
    // std::cout << "focus out" << std::endl;
}

void GameView::tick(){
    //input
    game->players[0]->inputState.up    = pressedKeys.contains(p1Controls.up);
    game->players[0]->inputState.left  = pressedKeys.contains(p1Controls.left);
    game->players[0]->inputState.right = pressedKeys.contains(p1Controls.right);

    game->players[1]->inputState.up    = pressedKeys.contains(p2Controls.up);
    game->players[1]->inputState.left  = pressedKeys.contains(p2Controls.left);
    game->players[1]->inputState.right = pressedKeys.contains(p2Controls.right);

    // update
    accumulator += targetFrameTime;
    frames++;
    game->update();

    int totalSeconds = static_cast<int>(accumulator / 1000.0);
    emit timeUpdated(totalSeconds);

    FrameData data{};
    data.currentFrame = frames;

    //draw
    for(auto e : playerWidgets) {
        e->sync(data);
    }
}