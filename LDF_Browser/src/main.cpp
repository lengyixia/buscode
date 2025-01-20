#include "inc/mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    if (argc > 1)
    {
        qDebug()<<"argv:"<<argv[1];
        //QString fullFileName(argv[1]);
        QString fullFileName=QString::fromLocal8Bit(argv[1]);
        w.openDbFile(fullFileName);
    }
    w.move(100,100);
    w.show();
    return a.exec();
}
