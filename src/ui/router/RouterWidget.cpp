#include "RouterWidget.h"

#include <QApplication>

RouterWidget::RouterWidget() {
    gameWidget = new GameWidget();
    mainMenu = new MainMenu();

    addWidget(gameWidget);
    addWidget(mainMenu);

    setCurrentWidget(mainMenu);

    connect(mainMenu, &MainMenu::startGame, this, [this] {
        setCurrentWidget(gameWidget);
    });

    connect(mainMenu, &MainMenu::quit, this, [] {
        QApplication::quit();
    });
}
