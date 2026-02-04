#include "mainwindow.h"
#include "Debus_Common.h"
#include "debusvbfdownloaderlib.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    vbfDownloadLibInit();
    char dllPath[512];
    getDebusDllPath(dllPath,512);
    QString path(dllPath);
    path+="/iEngine_Pro/iEngine_Pro.exe";
    DebusLibInitExt(path.toUtf8().data(),true);
    MainWindow w;
    w.show();
    int ret= a.exec();

    DebusLibExit();
    return ret;
}
