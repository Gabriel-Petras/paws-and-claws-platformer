#include "../include/mainwindow.h"
#include<iostream>

#include <QApplication>

#include <QDirIterator>
#include <QDebug>

void listQtResources() {
    QDirIterator it(":/Tiles", QDirIterator::Subdirectories);
    while (it.hasNext()) {
        std::cout << it.fileName().toStdString() << std::endl;
        it.next();
    }
}

int main(int argc, char *argv[])
{
    std::cout << "hello"<<std::endl;
    qDebug() << "hello";
    listQtResources();
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
