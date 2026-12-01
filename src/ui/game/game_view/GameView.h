#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QHash>
#include <QSet>
#include <QTimer>
#include <QLabel>

#include "ui/element/ElementWidget.h"
#include "core/game/Game.h"
#include "ui/asset_library/AssetLibrary.h"


class GameView : public QGraphicsView {
    Q_OBJECT
public:
    static constexpr int WORLD_TO_PIXELS = 100;

    static float worldToPixels(float value) {
       return WORLD_TO_PIXELS * value;
    }

    GameView(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    void focusOutEvent(QFocusEvent *e) override;

private:
    QTimer timer;
    QGraphicsScene *scene = nullptr;
    QSet<int> pressedKeys;

    double accumulator;
    int frames;
    double targetFps;
    double targetFrameTime;

    AssetLibrary assetLibrary;
    Game *game;

    QList<ElementWidget*> elementWidgets;
    QList<ElementWidget*> playerWidgets;

    void tick();
    void fitLevel();

signals:
    void gameOver();
};

#endif