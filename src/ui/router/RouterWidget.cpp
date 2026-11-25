#include "RouterWidget.h"

RouterWidget::RouterWidget() {
    gameWidget = new GameWidget();
    mainMenu = new MainMenu();

    addWidget(gameWidget);
    addWidget(mainMenu);

    setCurrentWidget(mainMenu);

    connect(mainMenu, &MainMenu::startGame, this, [this] {
        setCurrentWidget(gameWidget);
    });

    // connect(mainMenu, &MainMenu::, this, [this] {
    //     setCurrentWidget(gameWidget);
    // });
}