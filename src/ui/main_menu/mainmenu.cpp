#include "ui/main_menu/mainmenu.h"
#include <QVBoxLayout>

#include<QFile>
#include<QString>
#include<QLabel>

#include<QPixmap>
#include<QRect>
#include<QVector>
#include<QDebug>
#include<QPainter>
#include<algorithm>
#include<QTimer>

#include "ui/asset_library/AssetLibrary.h"


using namespace std;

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


    sheet = QPixmap(":/Clouds/Oblaci1.png");
    ground = AssetLibrary::getAsset(eAsset::GrassTopCenter);
    dirt = AssetLibrary::getAsset(eAsset::DirtBottomCenter);
    dogSheet = AssetLibrary::getAsset(eAsset::CharactersKarakter1);
    catSheet = AssetLibrary::getAsset(eAsset::CharactersKarakter2);

    setupTailAnimation();
    setupBlinkAnimation();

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

    setupClouds();
    mainlayout->addLayout(layout,240);
    mainlayout->setContentsMargins(40,40,110,60);

}
void MainMenu:: setupClouds(){

    if(sheet.isNull()){
        qWarning() << "Cant load clouds from resource";
        return;
    }

    const CloudPlacement clouds[] = {
        { QRect(32, 39, 32, 16), 10, 110, 1 },
        { QRect(4,  11, 27, 13), 80, 25, 4 },
        { QRect(34, 11, 29, 16), 40, 190, 3 },
        { QRect(0, 39, 32, 16), 270, 30, 2 },
        { QRect(66, 8, 27, 15), 360, 180, 1 },
        { QRect(64, 39, 32, 16), 200, 165, 3 },
        { QRect(32,  0, 32, 32), 360,  1, 4 },
        { QRect(64,  9, 32, 17), 660, 150, 3 },
        { QRect(66, 8, 27, 15),  300, 230, 3},
        { QRect(97, 6, 31, 20), 655, 20, 4 },
        { QRect(96, 32, 32, 20), 450, 170, 3},
        { QRect(96, 64, 32, 20), 550, 220, 3}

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


        labelCloud->show();
    }
}
void MainMenu::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);

    QPainter painter(this);
    const int groundY = drawGround(painter);
    drawDog(painter, groundY);
    drawCat(painter, groundY);

}
int MainMenu:: drawGround(QPainter& painter){



    if (ground.isNull() || ground.width() <= 0) return -1;

    int dirtDrawHeight = 0;
    int dirtY = height();

    if (!dirt.isNull() && dirt.width() > 0) {
        const int dirtHeight = 16;
        dirtDrawHeight = min(dirtHeight, min(dirt.height(), height()));
        dirtY = height() - dirtDrawHeight;

        if (dirtDrawHeight > 0) {
            for (int x = 0; x < width(); x += dirt.width()) {
                const int currentW = min(dirt.width(), width() - x);
                painter.drawPixmap(x, dirtY, dirt, 0, 0, currentW, dirtDrawHeight);
            }
        }
    }

    int groundHeight = 32;
    const int drawH = min(groundHeight, ground.height());
    const int y = dirtY - drawH;


    for (int x = 0; x < width(); x += ground.width()) {
        const int currentW = min(ground.width(), width() - x);
        painter.drawPixmap(x, y, ground, 0, 0, currentW, drawH);
    }

    return y;
}
void MainMenu:: drawDog(QPainter& painter, int groundY){
    if (dogSheet.isNull() || dogSheet.width()<4 || dogSheet.height()<4)
        return;

    const int frameSize = dogSheet.width() /4;
    const int index = tailFrames[tailFramesSteps[tailWagsLeft%tailFramesSteps.size()]];

    const int srcX = (index % 4) * frameSize;
    const int srcY = (index / 4) * frameSize;

    const int scale = 4;
    const int size = frameSize * scale;
    const int yOffset = 12;
    const int x = 80;
    const int y = groundY - size + yOffset;

    painter.drawPixmap(x,y, size, size, dogSheet, srcX, srcY, frameSize, frameSize);

}
void MainMenu:: setupTailAnimation(){
    tailTimer = new QTimer(this);
    connect(tailTimer, &QTimer::timeout, this, [this](){

        if(isPaused){
            isPaused = false;
            tailWagsLeft = 5;
            tailWagPosition = 0;
            update();
            tailTimer->start(130);
            return;
        }

        tailWagPosition = (tailWagPosition + 1) % static_cast<int>(tailFramesSteps.size());
        update();

        --tailWagsLeft;
        if(tailWagsLeft <= 0){
            tailWagPosition = 0;
            isPaused = true;
            update();
            tailTimer->start(2000);
        }

    });
    tailWagPosition = 0;
    isPaused = false;
    tailWagsLeft = 5;
    tailTimer->start(130);
}
void MainMenu:: drawCat(QPainter& painter, int groundY){
    if (catSheet.isNull() || catSheet.width()<=0 || catSheet.height() <=0)
        return;
    const int frameSize = catSheet.width()/4;
    const int index = isCatPaused
    ? blinkFrames[0]
    : blinkFrames[blinkSteps[blinkPosition % static_cast<int>(blinkSteps.size())]];

    const int srcX = (index %4) * frameSize;
    const int srcY = (index /4) * frameSize;

    const int scale = 4;
    const int size = frameSize * scale;

    const int dogSize = (dogSheet.width() > 0 ? (dogSheet.width() / 4) * scale : size);
    const int gap = 16;
    const int x = 80 + dogSize + gap;
    const int yOffset = 12;
    const int y = groundY - size + yOffset;

    painter.drawPixmap(x,y, size, size, catSheet, srcX, srcY, frameSize, frameSize);
}
void MainMenu:: setupBlinkAnimation(){
    blinkTimer = new QTimer(this);
    connect( blinkTimer, &QTimer::timeout, this, [this](){
        if(isCatPaused){
            isCatPaused = false;
            blinkPosition = false;
            blinksLeft = 3;
            update();
            blinkTimer->start(150);
            return;
        }

        blinkPosition = (blinkPosition + 1) % static_cast<int>(blinkSteps.size());
        update();
        --blinksLeft;

        if(blinksLeft <= 0){
            blinkPosition = 0;
            isCatPaused = true;
            update();
            blinkTimer->start(2500);
            return;
        }

    });

    blinkPosition = 0;
    blinksLeft = 0;
    isCatPaused = true;
    blinkTimer->start(2000);
}








