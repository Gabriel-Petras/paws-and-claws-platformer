#include "RouterWidget.h"

#include <QApplication>

RouterWidget::RouterWidget() {
    gameWidget = new GameWidget();
    mainMenu = new MainMenu();
    optionsWidget = new OptionsWidget();

    addWidget(gameWidget);
    addWidget(mainMenu);
    addWidget(optionsWidget);

    setCurrentWidget(mainMenu);

    bgMusic = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);

    bgMusic->setAudioOutput(audioOutput);
    bgMusic->setSource(QUrl("qrc:/music.mp3"));

    audioOutput->setVolume(0.5);
    bgMusic->setLoops(QMediaPlayer::Infinite);
    bgMusic->play();

    connect(mainMenu, &MainMenu::startGame, this, [this] {
        setCurrentWidget(gameWidget);
    });

    connect(mainMenu, &MainMenu::quit, this, [] {
        QApplication::quit();
    });

    connect(mainMenu, &MainMenu::openOptions, this, [this] {
        setCurrentWidget(optionsWidget);
    });

    connect(optionsWidget, &OptionsWidget::backClicked, this, [this]() {
        setCurrentWidget(mainMenu);
    });

    // Promena jačine zvuka
    connect(optionsWidget, &OptionsWidget::volumeChanged, this, [this](int value) {
        audioOutput->setVolume(value / 100.0);
    });

    // Mutiranje zvuka
    connect(optionsWidget, &OptionsWidget::muteToggled, this, [this](bool muted) {
        audioOutput->setMuted(muted);
    });

    connect(optionsWidget, &OptionsWidget::controlsChanged, this, [this](const PlayerControls &p1, const PlayerControls &p2) {
        gameWidget->setControls(p1, p2);
    });

    connect(optionsWidget, &OptionsWidget::skinsChanged, this, [this](eAsset p1Skin, eAsset p2Skin) {
        gameWidget->setSkins(p1Skin, p2Skin);
    });
}
