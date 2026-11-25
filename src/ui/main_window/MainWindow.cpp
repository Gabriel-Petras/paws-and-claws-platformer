#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "../game/game_view/GameView.h"
#include "ui/router/RouterWidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(new RouterWidget());
}

MainWindow::~MainWindow()
{
    delete ui;
}
