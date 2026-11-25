#include "ui/main_menu/mainmenu.h"
#include <QVBoxLayout>

#include<QFile>
#include<QString>
#include<QLabel>

MainMenu::MainMenu(QWidget *parent) : QWidget(parent) {


    setAttribute(Qt::WA_StyledBackground, true);

    QFile styleFile(":/Styles/mainmenu.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        this->setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        styleFile.close();
    }
    else { qWarning() << "Cant open QSS:" << styleFile.errorString(); };


    titleLabel = new QLabel("PAWS & CLAWS", this);
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);

    buttonPlay = new QPushButton("Play", this);
    buttonQuit = new QPushButton("Quit", this);
    buttonLevels = new QPushButton("Levels", this);
    buttonHowTo = new QPushButton("How to Play", this);
    buttonOptions = new QPushButton("Options", this);

    connect(buttonPlay, &QPushButton::clicked, this, &MainMenu::startGame);
    connect(buttonQuit, &QPushButton::clicked, this, &MainMenu::quit);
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

    int maxButtonWidth = 180;

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setSpacing(10);
    QHBoxLayout *mainlayout = new QHBoxLayout(this);

    layout->addWidget(titleLabel);

    for( QPushButton *btn : buttons ){
        btn->setFixedWidth(maxButtonWidth);
        layout->addWidget(btn, 0, Qt::AlignRight);
    }




    mainlayout->addLayout(layout,240);
    mainlayout->setContentsMargins(40,40,150,40);

}
