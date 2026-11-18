#include "mainmenu.h"
#include <QVBoxLayout>

MainMenu::MainMenu(QWidget *parent) : QWidget(parent) {

    buttonPlay = new QPushButton("Play", this);
    buttonQuit = new QPushButton("Quit", this);
    buttonLevels = new QPushButton("Levels", this);


    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->addWidget(buttonPlay, 0, Qt::AlignCenter);
    layout->addWidget(buttonLevels, 0, Qt::AlignCenter);
    layout->addWidget(buttonQuit, 0, Qt::AlignCenter);


    connect(buttonPlay, &QPushButton::clicked, this, &MainMenu::startGame);
    connect(buttonQuit, &QPushButton::clicked, this, &QWidget::close);
    connect(buttonLevels, &QPushButton::clicked, this, &MainMenu::openLevels);
}
