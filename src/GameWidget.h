#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QHash>
#include <QPixmap>
#include <QSet>
#include <QTimer>
#include "Game.h"


class GameWidget : public QGraphicsView {
    Q_OBJECT
public:
    explicit GameWidget(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    void focusOutEvent(QFocusEvent *e) override;

private:
    QTimer timer;
    QGraphicsScene *scene = nullptr;
    double accumulator;
    int frames;
    double targetFps;
    double targetFrameTime;
    Game game;

    void tick();
};

#endif // TESTWIDGET_H