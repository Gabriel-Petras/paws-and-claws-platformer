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
#include "ui/options/options.h"


class GameView : public QGraphicsView {
    Q_OBJECT
public:
    static constexpr int WORLD_TO_PIXELS = 100;

    static float worldToPixels(float value) {
       return WORLD_TO_PIXELS * value;
    }

    GameView(QWidget *parent = nullptr);

    void setControls(const PlayerControls &p1, const PlayerControls &p2) {
        p1Controls = p1;
        p2Controls = p2;
    }

    void setSkins(eAsset p1Skin, eAsset p2Skin) {
        p1CurrentSkin = p1Skin;
        p2CurrentSkin = p2Skin;
        if (playerWidgets.size() >= 2) {
            playerWidgets[0]->setAsset(p1Skin);
            playerWidgets[1]->setAsset(p2Skin);
        }
    }

    void pauseGame() {
        timer.stop();
        pressedKeys.clear();
    }

    void resumeGame() {
        timer.start(targetFrameTime);
        setFocus();
    }

    void restartGame() {
        accumulator = 0.0;
        frames = 0;
        pressedKeys.clear();

        //uklanjanje starih widgeta sa scene da ne pokazuju na obrisane objekte
        for (auto *w : elementWidgets) {
            scene->removeItem(w);
            delete w;
        }
        elementWidgets.clear();

        for (auto *w : playerWidgets) {
            scene->removeItem(w);
            delete w;
        }
        playerWidgets.clear();

        game->restartLevel();

        //ponovo kreiranje ElementWidget-a za nove objekte
        for (const auto element : game->elements) {
            auto e = new ElementWidget(element);
            elementWidgets.append(e);
            scene->addItem(e);
            e->sync();
        }
        for (const auto player : game->players) {
            auto e = new ElementWidget(player);
            playerWidgets.append(e);
            scene->addItem(e);
            e->sync();
        }

        //ponovo primeni izabrane skinove iz Options menija
        setSkins(p1CurrentSkin, p2CurrentSkin);

        emit timeUpdated(0);
    }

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

    PlayerControls p1Controls{Qt::Key_W, Qt::Key_A, Qt::Key_D};
    PlayerControls p2Controls{Qt::Key_Up, Qt::Key_Left, Qt::Key_Right};

    eAsset p1CurrentSkin = eAsset::CharactersCharacter1sprite1;
    eAsset p2CurrentSkin = eAsset::CharactersCharacter1sprite1;

signals:
    void gameOver();
    void timeUpdated(int totalSeconds);
};

#endif