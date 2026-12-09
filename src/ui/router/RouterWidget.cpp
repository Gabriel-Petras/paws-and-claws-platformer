#include "RouterWidget.h"

#include "ui/dialogs/StyledDialogs.h"

#include <QApplication>
#include <QMessageBox>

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
        gameWidget->gameView->restartGame();
        gameWidget->gameView->resumeGame();
        setCurrentWidget(gameWidget);
    });

    connect(mainMenu, &MainMenu::quit, this, [] {
        QApplication::quit();
    });

    connect(mainMenu, &MainMenu::openOptions, this, [this] {
        optionsOpenedFromGame = false;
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
        levelMakerWidget->startNewLevel();
        setCurrentWidget(levelMakerWidget);
    });

    connect(levelSelectWidget, &LevelSelectWidget::editCustomLevelRequested,
            this, [this](const CustomLevel &level) {
        QString errorMessage;
        if (!levelMakerWidget->editLevel(level, &errorMessage)) {
            StyledDialogs::showMessage(
                this, QMessageBox::Warning, "Open Custom Level", errorMessage);
            return;
        }
        setCurrentWidget(levelMakerWidget);
    });

    connect(levelMakerWidget, &LevelMakerWidget::backToLevels, this, [this] {
        setCurrentWidget(levelSelectWidget);
    });

    connect(levelMakerWidget, &LevelMakerWidget::customLevelsChanged,
            levelSelectWidget, &LevelSelectWidget::refreshCustomLevels);

    connect(optionsWidget, &OptionsWidget::backClicked, this, [this]() {
        if (optionsOpenedFromGame) {
            setCurrentWidget(gameWidget);
            gameWidget->gameView->resumeGame();
        } else {
            setCurrentWidget(mainMenu);
        }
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

    connect(gameWidget, &GameWidget::openOptions, this, [this] {
        optionsOpenedFromGame = true;
        setCurrentWidget(optionsWidget);
    });

    connect(gameWidget, &GameWidget::returnToMainMenu, this, [this]() {
        setCurrentWidget(mainMenu);
    });
}
