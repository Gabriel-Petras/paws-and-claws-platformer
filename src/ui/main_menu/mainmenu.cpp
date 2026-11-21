#include "ui/main_menu/mainmenu.h"
#include <QVBoxLayout>

MainMenu::MainMenu(QWidget *parent) : QWidget(parent) {

    this->setStyleSheet(R"(
        MainMenu {
            background: qlineargradient(
                x1: 0, y1: 0, x2: 1, y2: 1,
                stop: 0 #f3e8ff,
                stop: 0.55 #d8b4fe,
                stop: 1 #6b4c8a

            );
        }

        MainMenu QPushButton {
            color: #2e1a47;
            background-color: rgba(255, 255, 255, 195);
            border: 2px solid #9d7bc7;
            border-radius: 12px;
            padding: 10px 20px;
            font-weight: bold;
        }

        MainMenu QPushButton:hover {
            background-color: #ffffff;
            border-color: #7e57c2;
        }

        MainMenu QPushButton:pressed {
            background-color: #e9d5ff;
        }
)");


    buttonPlay = new QPushButton("Play", this);
    buttonQuit = new QPushButton("Quit", this);
    buttonLevels = new QPushButton("Levels", this);
    buttonHowTo = new QPushButton("How to Play", this);
    buttonOptions = new QPushButton("Options", this);

    connect(buttonPlay, &QPushButton::clicked, this, &MainMenu::startGame);
    connect(buttonQuit, &QPushButton::clicked, this, &QWidget::close);
    connect(buttonLevels, &QPushButton::clicked, this, &MainMenu::openLevels);
    connect(buttonHowTo, &QPushButton::clicked, this, &MainMenu::openHowTo);
    connect(buttonOptions, &QPushButton::clicked, this, &MainMenu::openOptions);

    QList<QPushButton*> buttons = {
        buttonPlay,
        buttonLevels,
        buttonHowTo,
        buttonOptions,
        buttonQuit
    };

    int maxButtonWidth = 150;

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setSpacing(2);
    QHBoxLayout *mainlayout = new QHBoxLayout(this);

    for( QPushButton *btn : buttons ){
        btn->setFixedWidth(maxButtonWidth);
        layout->addWidget(btn, 0, Qt::AlignRight);
    }




    mainlayout->addLayout(layout,240);
    mainlayout->setContentsMargins(40,40,150,40);

}
