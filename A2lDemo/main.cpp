#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setOrganizationName("DingYu");
    app.setApplicationName("A2lDemo");
    MainWindow w;
    w.show();
    return app.exec();
}
