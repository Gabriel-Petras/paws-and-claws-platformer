#include "ui/main_menu/mainmenu.h"
#include <QVBoxLayout>

#include<QFile>
#include<QString>
#include<QLabel>

#include<QPixmap>
#include<QRect>
#include<QVector>
#include<QDebug>

struct CloudPlacement{
    QRect sourceRect;
    int x;
    int y;
    int scale;

    CloudPlacement(QRect rect, int posX, int posY, int cloudScale)
        : sourceRect(rect), x(posX), y(posY), scale(cloudScale) {}
};

MainMenu::MainMenu(QWidget *parent) : QWidget(parent) {

    // setup za .qss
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

    int maxButtonWidth = 180;

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setSpacing(10);
    QHBoxLayout *mainlayout = new QHBoxLayout(this);

    layout->addWidget(titleLabel);

    for( QPushButton *btn : buttons ){
        btn->setFixedWidth(maxButtonWidth);
        layout->addWidget(btn, 0, Qt::AlignRight);
    }

    setupClouds();
    mainlayout->addLayout(layout,240);
    mainlayout->setContentsMargins(40,40,150,40);

}
void MainMenu:: setupClouds(){
    QPixmap sheet(":/Clouds/Oblaci.png");
    if(sheet.isNull()){
        qWarning() << "Cant load clouds from resource";
        return;
    }

    const CloudPlacement clouds[] = {
        { QRect(32, 39, 32, 16), 10, 110, 1 }, // 1
        { QRect(32, 39, 32, 16), 80, 100, 4 }, // 2
        { QRect(64,  9, 32, 17), 40, 190, 3 },
        { QRect( 64, 39, 32, 16), 270, 90, 2 }, // 3
        { QRect(32, 39, 32, 16), 360, 180, 1 },

        { QRect(64, 39, 32, 16), 200, 165, 3 },

        { QRect(64,  9, 32, 17), 360,  95, 4 },

        { QRect(64,  9, 32, 17), 660, 150, 3 },


        { QRect( 32, 39, 32, 16), 675, 20, 4 }

    };

    for (const CloudPlacement &cloud : clouds) {
        QPixmap part = sheet.copy(cloud.sourceRect);
        if (part.isNull()) {
            continue;
        }

        if (cloud.scale > 1){
            part = part.scaled(part.size()*cloud.scale,
                               Qt::KeepAspectRatio,
                               Qt::FastTransformation);
            }

        auto *labelCloud = new QLabel(this);
        labelCloud->setPixmap(part);
        labelCloud->setAttribute(Qt::WA_TranslucentBackground);
        labelCloud->setAttribute(Qt::WA_TransparentForMouseEvents);
        labelCloud->resize(part.size());
        labelCloud->move(cloud.x, cloud.y);
        labelCloud->raise();

        //QPixmap part = sheet.copy(cfg.sourceRect)
        //                       .scaled(cfg.sourceRect.size() * 3,
        //                                   Qt::KeepAspectRatio,
        //                                   Qt::FastTransformation);
    //if(titleLabel) labelCloud->stackUnder(titleLabel);

        labelCloud->show();

    }
}
