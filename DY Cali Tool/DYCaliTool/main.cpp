#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setOrganizationName("DY");
    a.setApplicationName("DY Cali Tool");
    MainWindow w;
    w.showMaximized();
    return a.exec();
}
