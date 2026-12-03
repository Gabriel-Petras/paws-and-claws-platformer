#include "RouterWidget.h"

#include <QApplication>

RouterWidget::RouterWidget() {
    gameWidget = new GameWidget();
    mainMenu = new MainMenu();
    optionsWidget = new OptionsWidget();
    levelSelectWidget = new LevelSelectWidget();
    levelMakerWidget = new LevelMakerWidget();

    addWidget(gameWidget);
    addWidget(mainMenu);
    addWidget(optionsWidget);
    addWidget(levelSelectWidget);
    addWidget(levelMakerWidget);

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

    connect(mainMenu, &MainMenu::openLevels, this, [this] {
        setCurrentWidget(levelSelectWidget);
    });

    connect(levelSelectWidget, &LevelSelectWidget::backToMenu, this, [this] {
        setCurrentWidget(mainMenu);
    });

    connect(levelSelectWidget, &LevelSelectWidget::levelSelected, this, [this](int, bool) {
        setCurrentWidget(gameWidget);
    });

    connect(levelSelectWidget, &LevelSelectWidget::createLevelRequested, this, [this] {
        setCurrentWidget(levelMakerWidget);
    });

    connect(levelMakerWidget, &LevelMakerWidget::backToLevels, this, [this] {
        setCurrentWidget(levelSelectWidget);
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
}
