#include "mainwindow.h"
#include <QDebug>
#include <QApplication>
#include "wizbus_basic.h"
#include <QThread>
#include <iostream>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);
    char dllpath[512];
    getDllPath(dllpath,512);
    QString path=QString(dllpath)+QString("\\iEngine_Pro.exe");
    qDebug()<<"path:"<<path;
    qDebug()<<"ret:"<<wbLibInitAndStartIengine(path.toLatin1().data(),false);
    MainWindow w;   
    w.show();
    int ret=a.exec();
    wbLibExit();

    std::cout<<"close!!!!!!!!!"<<std::endl;

    return ret;
}
