#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "GameWidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(new GameWidget());
}

MainWindow::~MainWindow()
{
    delete ui;
}
