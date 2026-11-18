#include "ui/main_window/MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a = QApplication(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
