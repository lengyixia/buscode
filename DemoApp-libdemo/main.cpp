#include "mainwindow.h"
#include <QDebug>
#include <QApplication>
#include "wizbus_basic.h"
#include <QThread>
#include <iostream>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);
    wbLibInit();
    MainWindow w;   
    w.show();
    int ret=a.exec();
    wbLibExit();

    std::cout<<"close!!!!!!!!!"<<std::endl;

    return ret;
}
