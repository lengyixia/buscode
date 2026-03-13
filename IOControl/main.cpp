#include "mainwindow.h"

#include <QApplication>
#include "Debus_Common.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    DebusLibInit();
    MainWindow w;
    w.show();
    return a.exec();
}
